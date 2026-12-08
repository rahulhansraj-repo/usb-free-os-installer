#include "common.h"
#include "kali/kali_setup_files.h"
#include "system/system_information.h"
#include "utilities/file_utilities.h"

int has_all_kali_setup_files(char drive_letter, char *missing_file, size_t capacity)
{
    const char *required_files[] = {
        ".disk\\info",              /* GRUB uses .disk to find the media */
        "boot\\grub\\grub.cfg",     /* GRUB boot menu                    */
        get_required_boot_file()    /* EFI loader, started by firmware   */
    };

    for (size_t index = 0; index < sizeof required_files / sizeof required_files[0]; index++) {
        if (drive_has_file(drive_letter, required_files[index])) continue;
        snprintf(missing_file, capacity, "%s", required_files[index]);
        return 0;
    }
    return 1;
}
