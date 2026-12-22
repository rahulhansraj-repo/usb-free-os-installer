#include "common.h"
#include "operating_systems/arch/arch_setup_files.h"
#include "system/system_information.h"
#include "utilities/file_utilities.h"

static int has_arch_root_filesystem(char drive_letter)
{
    return drive_has_file(drive_letter, ARCH_ROOT_FILESYSTEM)
        || drive_has_file(drive_letter, "arch\\x86_64\\airootfs.erofs");
}

int has_all_arch_setup_files(char drive_letter, char *missing_file, size_t capacity)
{
    const char *required_files[] = {
        "arch\\boot\\x86_64\\vmlinuz-linux",
        "arch\\boot\\x86_64\\initramfs-linux.img",
        get_required_boot_file()
    };

    for (size_t index = 0; index < sizeof required_files / sizeof required_files[0]; index++) {
        if (drive_has_file(drive_letter, required_files[index])) continue;
        snprintf(missing_file, capacity, "%s", required_files[index]);
        return 0;
    }
    if (has_arch_root_filesystem(drive_letter)) return 1;
    snprintf(missing_file, capacity, "%s", ARCH_ROOT_FILESYSTEM);
    return 0;
}
