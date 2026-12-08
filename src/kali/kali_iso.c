#include "common.h"
#include "kali/kali_iso.h"
#include "kali/kali_setup_files.h"
#include "installer/linux_live_media.h"
#include "system/system_information.h"
#include "utilities/file_utilities.h"
#include "utilities/text_utilities.h"

#define DISK_INFORMATION_CAPACITY 256

int recognizes_kali_iso(char drive_letter)
{
    char disk_information[DISK_INFORMATION_CAPACITY];
    return read_disk_information(drive_letter, disk_information, sizeof disk_information)
        && contains_case_insensitive(disk_information, "kali");
}

static void describe_missing_kali_file(const char *missing_file, char *reason)
{
    const char *description = "Wrong ISO: Kali boot files are missing.";
    if (strcmp(missing_file, get_required_boot_file()) == 0)
        description = "Wrong ISO: it does not match this PC's CPU.";
    snprintf(reason, MESSAGE_CAPACITY, "%s", description);
}

/* Files over 4 GB are fine: they go to the NTFS data partition. */
static int check_kali_files(const IsoImage *iso, char *reason)
{
    char missing_file[MAX_PATH];
    if (!drive_has_file(iso->mount_letter, KALI_LIVE_FILESYSTEM)) {
        snprintf(reason, MESSAGE_CAPACITY, "Use the Kali Live ISO. The Installer ISO needs a USB.");
        return 0;
    }
    if (!has_all_kali_setup_files(iso->mount_letter, missing_file, sizeof missing_file)) {
        describe_missing_kali_file(missing_file, reason);
        return 0;
    }
    return 1;
}

/* Finds the release number, e.g. "2026.2" in "Kali GNU/Linux Rolling 2026.2 ...". */
static void build_kali_os_name(const char *disk_information, char *os_name, size_t capacity)
{
    for (const char *cursor = disk_information; *cursor; cursor++) {
        int year = 0, release = 0, length = 0;
        if (sscanf(cursor, "%4d.%d%n", &year, &release, &length) == 2 && year >= 2000 && length >= 6) {
            snprintf(os_name, capacity, "Kali Linux %d.%d", year, release);
            return;
        }
    }
    snprintf(os_name, capacity, "Kali Linux");
}

int read_kali_iso_details(IsoImage *iso, char *reason)
{
    char disk_information[DISK_INFORMATION_CAPACITY];
    /* Kali's kernel is not signed, so it cannot start while Secure Boot is on. */
    if (!check_kali_files(iso, reason) || !check_unsigned_linux_firmware("Kali", reason)) return 0;
    read_disk_information(iso->mount_letter, disk_information, sizeof disk_information);
    build_kali_os_name(disk_information, iso->os_name, sizeof iso->os_name);
    build_live_media_details(disk_information, iso->details, sizeof iso->details);
    return 1;
}
