#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "console/console_input.h"
#include "console/progress_bar.h"
#include "installer/steps/preparation_steps.h"
#include "installer/cleanup/installer_rollback.h"
#include "system/disk/bitlocker.h"
#include "system/files/file_comparer.h"
#include "system/files/file_copier.h"
#include "system/disk/partition_manager.h"
#include "system/system_information.h"
#include "utilities/text_utilities.h"

static void ask_to_undo_changes(InstallerState *state)
{
    print_formatted("\n");
    if (ask_yes_or_no("Undo the changes now? (y/n): ")) {
        print_formatted("\n");
        undo_all_changes(state);
        return;
    }
    print_note(COLOR_DIM, "•", "Run usb_free_os_installer --cleanup later to undo.");
}

int pause_bitlocker_step(InstallerState *state)
{
    char error[MESSAGE_CAPACITY];
    char system_drive = get_system_drive_letter();

    begin_task("Checking BitLocker on %c:", system_drive);
    if (!is_bitlocker_protection_on(system_drive)) {
        finish_task_with_tag(COLOR_GREEN, "[ OFF]");
        return 1;
    }
    if (!suspend_bitlocker_protection(system_drive, error)) {
        finish_task(0);
        print_note(COLOR_RED, "×", "%s", error);
        print_note(COLOR_DIM, "•", "Nothing on this PC was changed.");
        return 0;
    }
    state->bitlocker_suspended = 1;
    save_installer_state(state);
    finish_task(1);
    print_note(COLOR_YELLOW, "└─", "BitLocker paused for the next 2 restarts.");
    return 1;
}

static void report_partition_failure(const char *error, int source_restored, char source_drive)
{
    print_note(COLOR_RED, "×", "%s", error);
    if (source_restored) print_note(COLOR_DIM, "•", "Drive %c: was left as it was.", source_drive);
    else print_note(COLOR_YELLOW, "!", "Open Disk Management and extend %c: again.", source_drive);
}

static int create_partition_task(InstallerState *state, const PartitionPlan *plan, unsigned long long gigabytes)
{
    char error[MESSAGE_CAPACITY];
    int source_restored = 1;

    begin_task("Creating partition %c:", plan->setup_drive);
    int created = create_setup_partition(plan, error, &source_restored);
    finish_task(created);
    if (!created) {
        report_partition_failure(error, source_restored, state->source_drive);
        undo_all_changes(state);
        return 0;
    }
    print_note(COLOR_DIM, "└─", "%s · %s · %llu GB", plan->label, plan->file_system, gigabytes);
    return 1;
}

int create_partition_step(InstallerState *state, const OperatingSystemInstaller *installer,
                          const PartitionLayout *layout)
{
    PartitionPlan plan = {
        state->source_drive, layout->setup_drive, state->setup_label,
        installer->file_system, layout->setup_gigabytes * BYTES_PER_GIBIBYTE
    };
    if (!create_partition_task(state, &plan, layout->setup_gigabytes)) return 0;
    state->setup_drive = layout->setup_drive;
    save_installer_state(state);
    return 1;
}

int create_data_partition_step(InstallerState *state, const OperatingSystemInstaller *installer,
                               const PartitionLayout *layout)
{
    if (!layout->data_gigabytes) return 1;
    PartitionPlan plan = {
        state->source_drive, layout->data_drive, state->data_label,
        installer->large_file_system, layout->data_gigabytes * BYTES_PER_GIBIBYTE
    };
    if (!create_partition_task(state, &plan, layout->data_gigabytes)) return 0;
    state->data_drive = layout->data_drive;
    save_installer_state(state);
    return 1;
}

typedef int (*FolderTreeAction)(const char *source, const CopyTargets *targets,
                                CopyProgress *progress, CopyProgressListener listener);

static int process_iso_files(char iso_drive, const InstallerState *state, FolderTreeAction action, CopyProgress *progress)
{
    char source[4] = { iso_drive, ':', 0 };
    char destination[4] = { state->setup_drive, ':', 0 };
    char large_file_destination[4] = { state->data_drive, ':', 0 };
    CopyTargets targets = {
        destination, state->data_drive ? large_file_destination : NULL, FAT32_MAXIMUM_FILE_BYTES
    };

    start_copy_progress(progress, calculate_folder_size(source));
    hide_cursor();
    draw_copy_progress_bar_now(progress);
    int succeeded = action(source, &targets, progress, draw_copy_progress_bar);
    clear_progress_bar();
    show_cursor();
    return succeeded;
}

static void report_copy_summary(const CopyProgress *progress)
{
    unsigned seconds = (unsigned)((GetTickCount64() - progress->start_tick) / 1000);
    print_note(COLOR_DIM, "└─", "%u files · %.1f GB · %um %02us", progress->copied_files,
               bytes_to_gigabytes(progress->total_bytes), seconds / 60, seconds % 60);
}

int copy_files_step(InstallerState *state, const IsoImage *iso)
{
    CopyProgress progress;
    int copied = process_iso_files(iso->mount_letter, state, copy_folder_tree, &progress);

    print_row_label("Copying files");
    finish_task(copied);
    if (!copied) {
        print_note(COLOR_RED, "×", "%s", progress.error);
        ask_to_undo_changes(state);
        return 0;
    }
    report_copy_summary(&progress);
    return 1;
}

int verify_files_step(InstallerState *state, const IsoImage *iso)
{
    CopyProgress progress;
    int identical = process_iso_files(iso->mount_letter, state, compare_folder_tree, &progress);

    print_row_label("Verifying files");
    finish_task(identical);
    if (!identical) {
        print_note(COLOR_RED, "×", "%s", progress.error);
        ask_to_undo_changes(state);
        return 0;
    }
    print_note(COLOR_DIM, "└─", "All %u files match the ISO.", progress.copied_files);
    return 1;
}

int adapt_copied_files_step(InstallerState *state, const OperatingSystemInstaller *installer)
{
    char error[MESSAGE_CAPACITY];
    if (!installer->adapt_copied_files) return 1;

    begin_task("Adapting boot files");
    int adapted = installer->adapt_copied_files(state->setup_drive, state->setup_label, error);
    finish_task(adapted);
    if (!adapted) {
        print_note(COLOR_RED, "×", "%s", error);
        ask_to_undo_changes(state);
    }
    return adapted;
}

static void undo_failed_boot_setup(InstallerState *state)
{
    print_formatted("\n");
    print_note(COLOR_YELLOW, "!", "Boot setup failed. Undoing the changes...");
    print_formatted("\n");
    undo_all_changes(state);
}

int configure_boot_step(InstallerState *state, const OperatingSystemInstaller *installer)
{
    int configured = installer->configure_boot(state);
    if (configured) save_installer_state(state);
    else undo_failed_boot_setup(state);
    return configured;
}
