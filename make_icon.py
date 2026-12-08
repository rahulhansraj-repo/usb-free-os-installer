"""
Builds app.ico for USB-Free OS Installer from a PNG image, with no extra
libraries. The image is scaled down to every icon size Windows uses.

Usage:  python make_icon.py [image.png]   ->  writes app.ico
"""
import struct
import sys
import zlib

ICON_SIZES = [16, 24, 32, 48, 64, 128, 256]
PNG_SIGNATURE = b"\x89PNG\r\n\x1a\n"


def read_png_chunks(data):
    """Returns the PNG header fields and the joined image data."""
    position, image_data, header = 8, b"", None
    while position < len(data):
        length, kind = struct.unpack(">I4s", data[position:position + 8])
        body = data[position + 8:position + 8 + length]
        if kind == b"IHDR":
            header = struct.unpack(">IIBBBBB", body)
        elif kind == b"IDAT":
            image_data += body
        position += 12 + length
    return header, image_data


def paeth_predictor(left, above, upper_left):
    estimate = left + above - upper_left
    distance_left = abs(estimate - left)
    distance_above = abs(estimate - above)
    distance_upper_left = abs(estimate - upper_left)
    if distance_left <= distance_above and distance_left <= distance_upper_left:
        return left
    return above if distance_above <= distance_upper_left else upper_left


def unfilter_scanline(filter_type, line, previous_line, bytes_per_pixel):
    for index in range(len(line)):
        left = line[index - bytes_per_pixel] if index >= bytes_per_pixel else 0
        above = previous_line[index]
        upper_left = previous_line[index - bytes_per_pixel] if index >= bytes_per_pixel else 0
        if filter_type == 1:
            line[index] = (line[index] + left) & 255
        elif filter_type == 2:
            line[index] = (line[index] + above) & 255
        elif filter_type == 3:
            line[index] = (line[index] + ((left + above) >> 1)) & 255
        elif filter_type == 4:
            line[index] = (line[index] + paeth_predictor(left, above, upper_left)) & 255
    return line


def split_pixels(line, bytes_per_pixel):
    if bytes_per_pixel == 4:
        return [tuple(line[index:index + 4]) for index in range(0, len(line), 4)]
    return [tuple(line[index:index + 3]) + (255,) for index in range(0, len(line), 3)]


def read_png_image(path):
    """Returns (width, height, rows) with rows as lists of RGBA tuples."""
    data = open(path, "rb").read()
    if data[:8] != PNG_SIGNATURE:
        sys.exit("%s is not a PNG file" % path)

    header, image_data = read_png_chunks(data)
    width, height, depth, color_type, _, _, interlace = header
    if depth != 8 or color_type not in (2, 6) or interlace:
        sys.exit("Only 8-bit, non-interlaced RGB/RGBA PNG files are supported")

    bytes_per_pixel = 4 if color_type == 6 else 3
    raw = zlib.decompress(image_data)
    stride = width * bytes_per_pixel
    previous_line = bytearray(stride)
    rows = []
    for row in range(height):
        start = row * (stride + 1)
        line = unfilter_scanline(raw[start], bytearray(raw[start + 1:start + 1 + stride]),
                                 previous_line, bytes_per_pixel)
        rows.append(split_pixels(line, bytes_per_pixel))
        previous_line = line
    return width, height, rows


def resize_image(width, height, rows, size):
    """Area-average downscale to size x size, keeping the image centred."""
    scale = max(width, height) / size
    offset_x = (size - width / scale) / 2
    offset_y = (size - height / scale) / 2
    totals = [[[0.0, 0.0, 0.0, 0.0, 0] for _ in range(size)] for _ in range(size)]

    for y in range(height):
        target_y = int(y / scale + offset_y)
        if not 0 <= target_y < size:
            continue
        for x in range(width):
            target_x = int(x / scale + offset_x)
            if not 0 <= target_x < size:
                continue
            red, green, blue, alpha = rows[y][x]
            cell = totals[target_y][target_x]
            cell[0] += red * alpha
            cell[1] += green * alpha
            cell[2] += blue * alpha
            cell[3] += alpha
            cell[4] += 1
    return [average_row(row) for row in totals]


def average_row(cells):
    line = bytearray()
    for red, green, blue, alpha, count in cells:
        if alpha > 0:
            line += bytes((round(red / alpha), round(green / alpha), round(blue / alpha), round(alpha / count)))
        else:
            line += bytes(4)
    return bytes(line)


def build_png_chunk(kind, data):
    body = kind + data
    return struct.pack(">I", len(data)) + body + struct.pack(">I", zlib.crc32(body) & 0xFFFFFFFF)


def encode_png_image(size, rows):
    raw = b"".join(b"\x00" + row for row in rows)
    return (PNG_SIGNATURE
            + build_png_chunk(b"IHDR", struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0))
            + build_png_chunk(b"IDAT", zlib.compress(raw, 9))
            + build_png_chunk(b"IEND", b""))


def build_icon_file(images):
    """Packs (size, png_bytes) pairs into the .ico format."""
    header = struct.pack("<HHH", 0, 1, len(images))
    offset = 6 + 16 * len(images)
    entries, blobs = b"", b""
    for size, data in images:
        dimension = 0 if size >= 256 else size
        entries += struct.pack("<BBBBHHII", dimension, dimension, 0, 0, 1, 32, len(data), offset)
        blobs += data
        offset += len(data)
    return header + entries + blobs


def main():
    source_path = sys.argv[1] if len(sys.argv) > 1 else "image.png"
    width, height, rows = read_png_image(source_path)
    images = [(size, encode_png_image(size, resize_image(width, height, rows, size))) for size in ICON_SIZES]
    with open("app.ico", "wb") as icon_file:
        icon_file.write(build_icon_file(images))
    print("Wrote app.ico from %s (%s px)" % (source_path, ", ".join(map(str, ICON_SIZES))))


if __name__ == "__main__":
    main()
