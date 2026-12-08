#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "installer/installer_rollback.h"
#include "installer/operating_system_installer.h"
#include "system/bitlocker.h"
#include "system/partition_manager.h"
#include "system/system_information.h"

/* The operating system module that made the entries knows how to remove them. */
static void undo_boot_entries(InstallerState *state)
{
    if (!state->setup_entry[0] && !state->ramdisk_entry[0]) return;
    begin_task("Removing boot entries");
    find_installer_by_family(state->family)->remove_boot_entries(state);
    finish_task(1);
}

/* Deletes one partition the installer made, only if it still carries its
 * label, and clears its letter in the state once it is gone. */
static int undo_partition(char *partition_drive, const char *label, char source_drive)
{
    char error[MESSAGE_CAPACITY];
    if (!*partition_drive || !source_drive) return 1;

    begin_task("Removing partition %c:", *partition_drive);
    if (!volume_has_label(*partition_drive, label)) {
        finish_task(0);
        print_note(COLOR_YELLOW, "!", "%c: is no longer %s, so it was left alone. "
                   "Remove it in Disk Management if needed.", *partition_drive, label);
        return 0;
    }
    if (!remove_setup_partition(*partition_drive, source_drive, error)) {
        finish_task(0);
        print_note(COLOR_RED, "×", "%s", error);
        print_note(COLOR_YELLOW, "!", "Finish this step in Disk Management.");
        return 0;
    }
    finish_task(1);
    print_note(COLOR_DIM, "└─", "The space was given back to %c:", source_drive);
    *partition_drive = 0;
    return 1;
}

/* The data partition sits right after the source drive, so it goes first. */
static int undo_partitions(InstallerState *state)
{
    int data_removed = undo_partition(&state->data_drive, state->data_label, state->source_drive);
    int setup_removed = undo_partition(&state->setup_drive, state->setup_label, state->source_drive);
    return data_removed && setup_removed;
}

static void undo_bitlocker_suspension(InstallerState *state)
{
    if (!state->bitlocker_suspended) return;
    begin_task("Turning BitLocker back on");
    finish_task(resume_bitlocker_protection(get_system_drive_letter()));
    state->bitlocker_suspended = 0;
}

/* Keeps the state file only while something is still left to undo. */
static void record_undo_result(const InstallerState *state, int partition_removed)
{
    if (partition_removed) delete_installer_state();
    else save_installer_state(state);
}

int undo_all_changes(InstallerState *state)
{
    set_cancel_key_blocked(1);
    undo_boot_entries(state);
    int partition_removed = undo_partitions(state);
    undo_bitlocker_suspension(state);
    set_cancel_key_blocked(0);
    record_undo_result(state, partition_removed);
    return partition_removed;
}
