#include "common.h"
#include "ubuntu/ubuntu_setup_files.h"
#include "system/system_information.h"
#include "utilities/file_utilities.h"

int has_all_ubuntu_setup_files(char drive_letter, char *missing_file, size_t capacity)
{
    const char *required_files[] = {
        ".disk\\info",              /* identifies the live media to GRUB */
        "casper\\vmlinuz",          /* Linux kernel of the live system   */
        "boot\\grub\\grub.cfg",     /* GRUB boot menu                    */
        get_required_boot_file()    /* shim, started by the firmware     */
    };

    for (size_t index = 0; index < sizeof required_files / sizeof required_files[0]; index++) {
        if (drive_has_file(drive_letter, required_files[index])) continue;
        snprintf(missing_file, capacity, "%s", required_files[index]);
        return 0;
    }
    return 1;
}
