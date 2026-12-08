#include "common.h"
#include "ubuntu/ubuntu_iso.h"
#include "ubuntu/ubuntu_setup_files.h"
#include "installer/linux_live_media.h"
#include "system/system_information.h"
#include "utilities/file_utilities.h"
#include "utilities/text_utilities.h"

int recognizes_ubuntu_iso(char drive_letter)
{
    return drive_has_file(drive_letter, ".disk\\info") && drive_has_folder(drive_letter, "casper");
}

static void describe_missing_ubuntu_file(const char *missing_file, char *reason)
{
    const char *description = "Wrong ISO: Ubuntu boot files are missing.";
    if (strcmp(missing_file, get_required_boot_file()) == 0)
        description = "Wrong ISO: it does not match this PC's CPU.";
    snprintf(reason, MESSAGE_CAPACITY, "%s", description);
}

/* .disk\info looks like: Ubuntu 24.04.1 LTS "Noble Numbat" - Release amd64 (20240827)
 * "Ubuntu 24.04.1 LTS ..." becomes "Ubuntu 24.04". */
static void build_ubuntu_os_name(const char *disk_information, char *os_name, size_t capacity)
{
    char name[20] = "Ubuntu";
    int major = 0, minor = 0;
    if (sscanf(disk_information, "%19s %d.%d", name, &major, &minor) == 3)
        snprintf(os_name, capacity, "%s %d.%02d", name, major, minor);
    else
        snprintf(os_name, capacity, "%s", name);
}

static int check_ubuntu_requirements(const IsoImage *iso, char *reason)
{
    char missing_file[MAX_PATH];
    if (!is_uefi_firmware()) {
        snprintf(reason, MESSAGE_CAPACITY, "Ubuntu needs a UEFI PC. This PC uses BIOS mode.");
        return 0;
    }
    if (!has_all_ubuntu_setup_files(iso->mount_letter, missing_file, sizeof missing_file)) {
        describe_missing_ubuntu_file(missing_file, reason);
        return 0;
    }
    if (!fits_on_fat32(iso->mount_letter)) {
        snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: a file is over 4 GB, too big for FAT32.");
        return 0;
    }
    return 1;
}

int read_ubuntu_iso_details(IsoImage *iso, char *reason)
{
    char disk_information[256];
    if (!check_ubuntu_requirements(iso, reason)) return 0;
    if (!read_disk_information(iso->mount_letter, disk_information, sizeof disk_information) ||
        !contains_case_insensitive(disk_information, "ubuntu")) {
        snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: this is not an Ubuntu ISO.");
        return 0;
    }
    build_ubuntu_os_name(disk_information, iso->os_name, sizeof iso->os_name);
    build_live_media_details(disk_information, iso->details, sizeof iso->details);
    return 1;
}
