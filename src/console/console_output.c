#include "common.h"
#include "console/console_output.h"

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

#define OUTPUT_BUFFER_CAPACITY 4096

static int console_attached = 0;
static int colors_supported = 0;

static void restore_console(void)
{
    if (colors_supported) print_formatted(COLOR_RESET "\x1b[?25h");
}

void initialize_console(void)
{
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;
    if (!GetConsoleMode(output, &mode)) return;
    console_attached = 1;
    colors_supported = SetConsoleMode(output, mode | ENABLE_PROCESSED_OUTPUT | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
    atexit(restore_console);
}

int is_console_attached(void)
{
    return console_attached;
}

static int is_escape_sequence_start(const char *text)
{
    return text[0] == '\x1b' && text[1] == '[';
}

static const char *skip_escape_sequence(const char *text)
{
    text += 2;
    while (*text && !(*text >= 0x40 && *text <= 0x7e)) text++;
    return *text ? text + 1 : text;
}

/* Number of screen columns a UTF-8 string with colour codes takes. */
int visible_length(const char *text)
{
    int columns = 0;
    while (*text) {
        if (is_escape_sequence_start(text)) {
            text = skip_escape_sequence(text);
            continue;
        }
        if (((unsigned char)*text & 0xC0) != 0x80) columns++;
        text++;
    }
    return columns;
}

static void strip_escape_sequences(char *text)
{
    const char *read = text;
    char *write = text;
    while (*read) {
        if (is_escape_sequence_start(read)) {
            read = skip_escape_sequence(read);
            continue;
        }
        *write++ = *read++;
    }
    *write = 0;
}

/* Writes UTF-16 to the console so box characters show on any code page. */
static void write_to_console_window(const char *text)
{
    wchar_t wide_text[OUTPUT_BUFFER_CAPACITY];
    DWORD written;
    int length = MultiByteToWideChar(CP_UTF8, 0, text, -1, wide_text, OUTPUT_BUFFER_CAPACITY);
    if (length > 1) WriteConsoleW(GetStdHandle(STD_OUTPUT_HANDLE), wide_text, (DWORD)(length - 1), &written, NULL);
}

static void write_to_standard_output(const char *text)
{
    fputs(text, stdout);
    fflush(stdout);
}

void print_formatted(const char *format, ...)
{
    char text[OUTPUT_BUFFER_CAPACITY];
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(text, sizeof text, format, arguments);
    va_end(arguments);

    if (!colors_supported) strip_escape_sequences(text);
    if (console_attached) write_to_console_window(text);
    else write_to_standard_output(text);
}

void print_repeated(const char *glyph, int count)
{
    char text[2048];
    size_t glyph_length = strlen(glyph), length = 0;
    for (int index = 0; index < count && length + glyph_length < sizeof text; index++) {
        memcpy(text + length, glyph, glyph_length);
        length += glyph_length;
    }
    text[length] = 0;
    print_formatted("%s", text);
}

void clear_screen(void)
{
    if (colors_supported) print_formatted("\x1b[2J\x1b[3J\x1b[H");
}

void hide_cursor(void)
{
    print_formatted("\x1b[?25l");
}

void show_cursor(void)
{
    print_formatted("\x1b[?25h");
}
