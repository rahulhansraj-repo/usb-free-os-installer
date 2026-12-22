#include "common.h"
#include "installer/iso_image.h"
#include "system/disk/iso_mounter.h"

#define MINIMUM_ISO_BYTES (512 * BYTES_PER_MEBIBYTE)

static int has_iso_extension(const char *path)
{
    const char *extension = strrchr(path, '.');
    return extension && _stricmp(extension, ".iso") == 0;
}

int validate_iso_path(const char *path, IsoImage *iso, char *reason)
{
    WIN32_FILE_ATTRIBUTE_DATA attributes = { 0 };
    const char *problem = NULL;

    if (!*path) problem = "Wrong path: nothing was entered.";
    else if (!GetFileAttributesExA(path, GetFileExInfoStandard, &attributes)) problem = "Wrong path: no file exists there.";
    else if (attributes.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) problem = "Wrong path: that is a folder, not a file.";
    else if (!has_iso_extension(path)) problem = "Wrong path: the file is not an .iso file.";
    else if (!GetFullPathNameA(path, MAX_PATH, iso->path, NULL)) problem = "Wrong path: it could not be read.";

    if (problem) {
        snprintf(reason, MESSAGE_CAPACITY, "%s", problem);
        return 0;
    }
    iso->size_bytes = ((unsigned long long)attributes.nFileSizeHigh << 32) | attributes.nFileSizeLow;
    if (iso->size_bytes >= MINIMUM_ISO_BYTES) return 1;
    snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: too small to be a setup ISO.");
    return 0;
}

int mount_iso_image(IsoImage *iso, char *reason)
{
    iso->mount_letter = mount_iso_file(iso->path, &iso->mount_handle);
    if (iso->mount_letter) return 1;
    snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: Windows could not open this file.");
    return 0;
}

void unmount_iso_image(IsoImage *iso)
{
    if (!iso || !iso->mount_letter) return;
    unmount_iso_file(iso->mount_handle);
    iso->mount_handle = NULL;
    iso->mount_letter = 0;
}
