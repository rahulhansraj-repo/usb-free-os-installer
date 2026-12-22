#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "installer/steps/boot_backup_step.h"
#include "installer/steps/firmware_boot_steps.h"
#include "system/boot/boot_configuration.h"
#include "system/boot/firmware_boot_entry.h"

static int firmware_entry_step(InstallerState *state)
{
    char error[MESSAGE_CAPACITY];

    begin_task("Creating firmware boot entry");
    int created = create_firmware_boot_entry(state->os_name, state->setup_drive,
                                             state->setup_entry, sizeof state->setup_entry, error);
    save_installer_state(state);
    finish_task(created);
    if (!created) print_note(COLOR_RED, "×", "%s", error);
    return created;
}

static int firmware_one_time_boot_step(const InstallerState *state)
{
    char error[MESSAGE_CAPACITY];

    begin_task("Setting one-time boot (BootNext)");
    int armed = set_firmware_one_time_boot(state->setup_entry, error);
    finish_task(armed);
    if (!armed) print_note(COLOR_RED, "×", "%s", error);
    return armed;
}

static int firmware_check_step(const InstallerState *state)
{
    begin_task("Checking firmware boot manager");
    int confirmed = is_firmware_one_time_boot_set(state->setup_entry);
    finish_task(confirmed);
    if (!confirmed) print_note(COLOR_RED, "×", "The one-time boot entry is not set.");
    return confirmed;
}

int configure_firmware_boot(InstallerState *state)
{
    return backup_boot_step(state)
        && firmware_entry_step(state)
        && firmware_one_time_boot_step(state)
        && firmware_check_step(state);
}

void remove_firmware_boot_entries(InstallerState *state)
{
    if (!state->setup_entry[0]) return;
    clear_firmware_one_time_boot();
    delete_boot_entry(state->setup_entry);
    state->setup_entry[0] = 0;
}
