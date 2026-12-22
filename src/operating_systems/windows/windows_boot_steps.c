#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "installer/steps/boot_backup_step.h"
#include "operating_systems/windows/windows_boot_manager.h"
#include "operating_systems/windows/windows_boot_steps.h"

static int windows_ramdisk_entry_step(InstallerState *state)
{
    char error[MESSAGE_CAPACITY];

    begin_task("Creating RAM disk entry");
    int created = create_windows_ramdisk_entry(state->os_name, state->setup_drive,
                                               state->ramdisk_entry, sizeof state->ramdisk_entry, error);
    save_installer_state(state);
    finish_task(created);
    if (!created) print_note(COLOR_RED, "×", "%s", error);
    return created;
}

static int windows_setup_entry_step(InstallerState *state)
{
    char error[MESSAGE_CAPACITY];

    begin_task("Creating setup boot entry");
    int created = create_windows_setup_entry(state->os_name, state->setup_drive, state->ramdisk_entry,
                                             state->setup_entry, sizeof state->setup_entry, error);
    save_installer_state(state);
    finish_task(created);
    if (!created) print_note(COLOR_RED, "×", "%s", error);
    return created;
}

static int windows_one_time_boot_step(const InstallerState *state)
{
    char error[MESSAGE_CAPACITY];

    begin_task("Setting one-time boot");
    int armed = set_windows_one_time_boot(state->setup_entry, error);
    finish_task(armed);
    if (!armed) print_note(COLOR_RED, "×", "%s", error);
    return armed;
}

static int windows_boot_manager_check_step(const InstallerState *state)
{
    begin_task("Checking boot manager");
    int confirmed = is_windows_one_time_boot_set(state->setup_entry);
    finish_task(confirmed);
    if (!confirmed) print_note(COLOR_RED, "×", "The one-time boot entry is not set.");
    return confirmed;
}

int configure_windows_boot(InstallerState *state)
{
    return backup_boot_step(state)
        && windows_ramdisk_entry_step(state)
        && windows_setup_entry_step(state)
        && windows_one_time_boot_step(state)
        && windows_boot_manager_check_step(state);
}
