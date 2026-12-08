#include "common.h"
#include "system/firmware_boot_entry.h"
#include "system/boot_configuration.h"
#include "system/system_information.h"
#include "utilities/text_utilities.h"

/* Points the firmware entry at \EFI\BOOT\BOOTX64.EFI on the setup partition. */
static int configure_firmware_boot_entry(const char *entry, char setup_drive, char *error)
{
    return run_bcdedit(error, "/set %s device partition=%c:", entry, setup_drive)
        && run_bcdedit(error, "/set %s path \\%s", entry, get_required_boot_file());
}

/* Copying {bootmgr} is how bcdedit creates a new firmware application entry. */
int create_firmware_boot_entry(const char *os_name, char setup_drive,
                               char *entry, size_t entry_capacity, char *error)
{
    if (!create_bcdedit_entry(entry, entry_capacity, error, "/copy {bootmgr} /d \"%s Setup\"", os_name))
        return 0;
    return configure_firmware_boot_entry(entry, setup_drive, error);
}

int set_firmware_one_time_boot(const char *entry, char *error)
{
    return run_bcdedit(error, "/set {fwbootmgr} bootsequence %s", entry);
}

int is_firmware_one_time_boot_set(const char *entry)
{
    return run_bcdedit(NULL, "/enum {fwbootmgr}") && contains_case_insensitive(get_bcdedit_output(), entry);
}

void clear_firmware_one_time_boot(void)
{
    run_bcdedit(NULL, "/deletevalue {fwbootmgr} bootsequence");
}
