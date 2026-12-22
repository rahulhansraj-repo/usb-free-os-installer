#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "console/console_input.h"
#include "installer/workflows/installer_workflow.h"
#include "installer/steps/drive_selection_step.h"
#include "installer/installer_exit.h"
#include "installer/cleanup/installer_rollback.h"
#include "installer/installer_screens.h"
#include "installer/installer_settings.h"
#include "installer/installer_state.h"
#include "installer/steps/iso_selection_step.h"
#include "installer/cleanup/leftover_cleanup.h"
#include "operating_systems/operating_system_installer.h"
#include "installer/partition_layout.h"
#include "installer/steps/power_check_step.h"
#include "installer/steps/preparation_steps.h"
#include "installer/cleanup/recorded_partitions.h"
#include "system/disk/drive_list.h"
#include "system/system_information.h"

#define RESTART_MESSAGE_MILLISECONDS 1500

static int offer_to_remove_leftovers(void)
{
    LeftoverPartitions leftovers;
    print_formatted("\n");
    if (!find_leftover_partitions(&leftovers) || !leftovers.count) return 1;

    print_section_header(0, "LEFTOVER SETUP FOUND");
    show_leftover_partitions(&leftovers);
    print_formatted("\n");
    if (!ask_yes_or_no("Remove them and start fresh? (y/n): ")) stop_and_close_installer(NULL);
    print_formatted("\n");
    return remove_leftover_partitions(&leftovers);
}

static int offer_to_remove_earlier_setup(void)
{
    InstallerState earlier_state;
    if (!load_installer_state(&earlier_state)) return offer_to_remove_leftovers();

    print_section_header(0, "EARLIER SETUP FOUND");
    if (!update_recorded_partitions(&earlier_state))
        return clear_outdated_record(&earlier_state) && offer_to_remove_leftovers();

    print_formatted("\n");
    show_cleanup_summary(&earlier_state);
    print_formatted("\n");
    if (!ask_yes_or_no("Remove it and start fresh? (y/n): ")) stop_and_close_installer(NULL);
    print_formatted("\n");
    return undo_all_changes(&earlier_state);
}

static void show_iso_warning(const IsoImage *iso)
{
    if (iso->warning[0]) print_note(COLOR_YELLOW, "!", "%s", iso->warning);
}

static void prepare_installer_state(InstallerState *state, const IsoImage *iso, char source_drive,
                                    const PartitionLayout *layout)
{
    memset(state, 0, sizeof *state);
    snprintf(state->family, sizeof state->family, "%s", iso->installer->family_key);
    state->source_drive = source_drive;
    iso->installer->build_partition_label(iso, state->setup_label, sizeof state->setup_label);
    if (layout->data_gigabytes)
        snprintf(state->data_label, sizeof state->data_label, "%s", iso->installer->large_file_label);
    snprintf(state->os_name, sizeof state->os_name, "%s", iso->os_name);
}

static void confirm_installation(IsoImage *iso, const InstallerState *state, const PartitionLayout *layout)
{
    print_section_header(3, "PREPARE");
    show_summary(iso, state, layout);
    print_formatted("\n");
    print_note(COLOR_YELLOW, "!", "Partitions and boot settings will be changed.");
    print_formatted("\n");
    if (!ask_yes_or_no("Type (y/n)  y = continue  n = stop and close: ")) stop_and_close_installer(iso);
    print_formatted("\n");
}

static int prepare_setup_drive(InstallerState *state, IsoImage *iso, const PartitionLayout *layout)
{
    const OperatingSystemInstaller *installer = iso->installer;
    set_cancel_key_blocked(1);
    int prepared = pause_bitlocker_step(state)
                && create_partition_step(state, installer, layout)
                && create_data_partition_step(state, installer, layout)
                && copy_files_step(state, iso)
                && verify_files_step(state, iso)
                && adapt_copied_files_step(state, installer)
                && configure_boot_step(state, installer);
    unmount_iso_image(iso);
    set_cancel_key_blocked(0);
    return prepared;
}

static void restart_step(const InstallerState *state, const OperatingSystemInstaller *installer)
{
    char first_tip[96], second_tip[96];
    installer->build_final_tips(state, first_tip, second_tip, sizeof first_tip);
    show_final_screen(state->os_name, first_tip, second_tip);
    if (!ask_yes_or_no("Restart now? (y/n): ")) {
        print_note(COLOR_DIM, "•", "Restart whenever you are ready to install.");
        wait_for_enter_to_exit();
        return;
    }
    print_formatted("\n");
    print_note(COLOR_GREEN, "•", "Restarting in 5 seconds...");
    restart_computer();
    Sleep(RESTART_MESSAGE_MILLISECONDS);
}

int run_installer(void)
{
    InstallerState state;
    IsoImage iso;
    PartitionLayout layout;

    if (!offer_to_remove_earlier_setup()) {
        wait_for_enter_to_exit();
        return 1;
    }

    select_iso_step(&iso);
    show_iso_warning(&iso);
    plan_partition_sizes(&iso, &layout);
    char source_drive = select_drive_step(total_layout_gigabytes(&layout), &iso);

    if (!assign_partition_letters(&layout)) {
        print_note(COLOR_RED, "×", "No free drive letter is left for the setup partition.");
        unmount_iso_image(&iso);
        wait_for_enter_to_exit();
        return 1;
    }

    check_power_step(&iso);
    prepare_installer_state(&state, &iso, source_drive, &layout);
    confirm_installation(&iso, &state, &layout);
    if (!prepare_setup_drive(&state, &iso, &layout)) {
        wait_for_enter_to_exit();
        return 1;
    }
    restart_step(&state, iso.installer);
    return 0;
}
