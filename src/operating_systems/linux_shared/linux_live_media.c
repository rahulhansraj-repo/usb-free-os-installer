#include "common.h"
#include "operating_systems/linux_shared/linux_live_media.h"
#include "system/files/file_copier.h"
#include "system/system_information.h"
#include "utilities/text_utilities.h"

int read_disk_information(char drive_letter, char *text, size_t capacity)
{
    char path[MAX_PATH];
    snprintf(path, sizeof path, "%c:\\.disk\\info", drive_letter);
    FILE *file = fopen(path, "r");
    if (!file) return 0;
    if (!fgets(text, (int)capacity, file)) text[0] = 0;
    fclose(file);
    trim_whitespace(text);
    return text[0] != 0;
}

void build_live_media_details(const char *disk_information, char *details, size_t capacity)
{
    const char *separator = strstr(disk_information, " - ");
    int length = separator ? (int)(separator - disk_information) : (int)strlen(disk_information);
    snprintf(details, capacity, "%.*s", length, disk_information);
}

int fits_on_fat32(char drive_letter)
{
    char root[4] = { drive_letter, ':', 0 };
    return find_largest_file_size(root) <= FAT32_MAXIMUM_FILE_BYTES;
}

int check_signed_linux_firmware(const char *distribution_name, char *reason)
{
    if (is_uefi_firmware()) return 1;
    snprintf(reason, MESSAGE_CAPACITY, "%s needs a UEFI PC. This PC uses BIOS mode.", distribution_name);
    return 0;
}

void describe_missing_live_file(const char *distribution_name, const char *missing_file, char *reason)
{
    if (strcmp(missing_file, get_required_boot_file()) == 0)
        snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: it does not match this PC's CPU.");
    else
        snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: %s boot files are missing.", distribution_name);
}

int check_unsigned_linux_firmware(const char *distribution_name, char *reason)
{
    if (!check_signed_linux_firmware(distribution_name, reason)) return 0;
    if (is_secure_boot_enabled()) {
        snprintf(reason, MESSAGE_CAPACITY, "Turn off Secure Boot first. %s is not signed for it.", distribution_name);
        return 0;
    }
    return 1;
}
