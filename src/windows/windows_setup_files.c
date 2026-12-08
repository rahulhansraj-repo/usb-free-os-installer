#include "common.h"
#include "windows/windows_setup_files.h"
#include "system/system_information.h"
#include "utilities/file_utilities.h"

/* Windows images come as install.wim or, in smaller ISOs, install.esd. */
int find_windows_install_image(char drive_letter, char *path, size_t capacity)
{
    snprintf(path, capacity, "%c:\\sources\\install.wim", drive_letter);
    if (file_exists(path)) return 1;
    snprintf(path, capacity, "%c:\\sources\\install.esd", drive_letter);
    return file_exists(path);
}

int has_all_windows_setup_files(char drive_letter, char *missing_file, size_t capacity)
{
    const char *required_files[] = {
        "setup.exe", "sources\\boot.wim", "boot\\boot.sdi", get_required_boot_file()
    };
    char install_image[MAX_PATH];

    for (size_t index = 0; index < sizeof required_files / sizeof required_files[0]; index++) {
        if (drive_has_file(drive_letter, required_files[index])) continue;
        snprintf(missing_file, capacity, "%s", required_files[index]);
        return 0;
    }
    if (find_windows_install_image(drive_letter, install_image, sizeof install_image)) return 1;
    snprintf(missing_file, capacity, "sources\\install.wim");
    return 0;
}
