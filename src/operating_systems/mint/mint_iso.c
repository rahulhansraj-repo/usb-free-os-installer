#include "common.h"
#include "operating_systems/linux_shared/linux_live_media.h"
#include "operating_systems/mint/mint_iso.h"
#include "operating_systems/mint/mint_setup_files.h"
#include "utilities/file_utilities.h"
#include "utilities/text_utilities.h"

#define DISK_INFORMATION_CAPACITY 256

int recognizes_mint_iso(char drive_letter)
{
    char disk_information[DISK_INFORMATION_CAPACITY];
    return drive_has_folder(drive_letter, "casper")
        && read_disk_information(drive_letter, disk_information, sizeof disk_information)
        && contains_case_insensitive(disk_information, "Linux Mint");
}

static int check_mint_files(const IsoImage *iso, char *reason)
{
    char missing_file[MAX_PATH];
    if (!has_all_mint_setup_files(iso->mount_letter, missing_file, sizeof missing_file)) {
        describe_missing_live_file("Linux Mint", missing_file, reason);
        return 0;
    }
    if (!fits_on_fat32(iso->mount_letter)) {
        snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: a file is over 4 GB, too big for FAT32.");
        return 0;
    }
    return 1;
}

static void build_mint_os_name(const char *disk_information, char *os_name, size_t capacity)
{
    char version[12] = "";
    if (sscanf(disk_information, "Linux Mint %11[0-9.]", version) == 1)
        snprintf(os_name, capacity, "Linux Mint %s", version);
    else
        snprintf(os_name, capacity, "Linux Mint");
}

int read_mint_iso_details(IsoImage *iso, char *reason)
{
    char disk_information[DISK_INFORMATION_CAPACITY] = "";
    if (!check_mint_files(iso, reason) || !check_signed_linux_firmware("Linux Mint", reason)) return 0;
    read_disk_information(iso->mount_letter, disk_information, sizeof disk_information);
    build_mint_os_name(disk_information, iso->os_name, sizeof iso->os_name);
    build_live_media_details(disk_information, iso->details, sizeof iso->details);
    return 1;
}
