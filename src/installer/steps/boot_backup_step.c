#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "installer/steps/boot_backup_step.h"
#include "system/boot/boot_configuration.h"
#include "system/system_information.h"

int backup_boot_step(InstallerState *state)
{
    char error[MESSAGE_CAPACITY];
    build_boot_backup_path(get_system_drive_letter(), state->backup_path, sizeof state->backup_path);

    begin_task("Backing up boot settings");
    int backed_up = backup_boot_configuration(state->backup_path, error);
    finish_task(backed_up);
    if (backed_up) print_note(COLOR_DIM, "└─", "%s", state->backup_path);
    else print_note(COLOR_RED, "×", "%s", error);
    return backed_up;
}
