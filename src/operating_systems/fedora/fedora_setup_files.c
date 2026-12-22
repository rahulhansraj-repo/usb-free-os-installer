#include "common.h"
#include "operating_systems/fedora/fedora_setup_files.h"
#include "system/system_information.h"
#include "utilities/file_utilities.h"

int has_all_fedora_setup_files(char drive_letter, char *missing_file, size_t capacity)
{
    const char *required_files[] = {
        "LiveOS\\squashfs.img",
        "EFI\\BOOT\\grub.cfg",
        get_required_boot_file()
    };
    return drive_has_all_files(drive_letter, required_files, sizeof required_files / sizeof required_files[0],
                               missing_file, capacity);
}
