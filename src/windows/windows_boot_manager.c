#include "common.h"
#include "windows/windows_boot_manager.h"
#include "system/boot_configuration.h"
#include "system/system_information.h"
#include "utilities/text_utilities.h"

static const char *get_windows_loader_name(void)
{
    return is_uefi_firmware() ? "winload.efi" : "winload.exe";
}

/* Tells the RAM disk where boot.sdi is. */
static int configure_windows_ramdisk_entry(const char *entry, char setup_drive, char *error)
{
    return run_bcdedit(error, "/set %s ramdisksdidevice partition=%c:", entry, setup_drive)
        && run_bcdedit(error, "/set %s ramdisksdipath \\boot\\boot.sdi", entry);
}

int create_windows_ramdisk_entry(const char *os_name, char setup_drive,
                                 char *entry, size_t entry_capacity, char *error)
{
    if (!create_bcdedit_entry(entry, entry_capacity, error, "/create /d \"%s Setup Ramdisk\" /device", os_name))
        return 0;
    return configure_windows_ramdisk_entry(entry, setup_drive, error);
}

/* Points the entry at boot.wim on the setup partition and starts it as WinPE. */
static int configure_windows_setup_entry(const char *entry, char setup_drive, const char *ramdisk_entry, char *error)
{
    char device[256];
    snprintf(device, sizeof device, "ramdisk=[%c:]\\sources\\boot.wim,%s", setup_drive, ramdisk_entry);
    return run_bcdedit(error, "/set %s device %s", entry, device)
        && run_bcdedit(error, "/set %s osdevice %s", entry, device)
        && run_bcdedit(error, "/set %s path \\windows\\system32\\boot\\%s", entry, get_windows_loader_name())
        && run_bcdedit(error, "/set %s systemroot \\windows", entry)
        && run_bcdedit(error, "/set %s winpe yes", entry)
        && run_bcdedit(error, "/set %s detecthal yes", entry);
}

int create_windows_setup_entry(const char *os_name, char setup_drive, const char *ramdisk_entry,
                               char *entry, size_t entry_capacity, char *error)
{
    if (!create_bcdedit_entry(entry, entry_capacity, error, "/create /d \"%s Setup\" /application osloader", os_name))
        return 0;
    return configure_windows_setup_entry(entry, setup_drive, ramdisk_entry, error);
}

int set_windows_one_time_boot(const char *entry, char *error)
{
    return run_bcdedit(error, "/bootsequence %s", entry);
}

int is_windows_one_time_boot_set(const char *entry)
{
    return run_bcdedit(NULL, "/enum {bootmgr}") && contains_case_insensitive(get_bcdedit_output(), entry);
}

void clear_windows_one_time_boot(void)
{
    run_bcdedit(NULL, "/deletevalue {bootmgr} bootsequence");
}
