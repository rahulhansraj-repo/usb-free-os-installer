#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "console/console_input.h"
#include "installer/workflows/cleanup_workflow.h"
#include "installer/installer_exit.h"
#include "installer/cleanup/installer_rollback.h"
#include "installer/installer_screens.h"
#include "installer/installer_state.h"
#include "installer/cleanup/leftover_cleanup.h"
#include "installer/cleanup/recorded_partitions.h"

static void report_cleanup_result(int removed_everything)
{
    if (removed_everything) print_note(COLOR_GREEN, "•", "Cleanup finished. Everything was removed.");
    else print_note(COLOR_YELLOW, "!", "Cleanup finished with warnings (see above).");
}

static void confirm_cleanup(void)
{
    print_formatted("\n");
    if (!ask_yes_or_no("Type (y/n)  y = remove  n = stop and close: ")) stop_and_close_installer(NULL);
    print_formatted("\n");
}

static int clean_leftover_partitions(void);

static int clean_recorded_setup(InstallerState *state)
{
    if (!update_recorded_partitions(state)) return clear_outdated_record(state) && clean_leftover_partitions();
    print_formatted("\n");
    show_cleanup_summary(state);
    confirm_cleanup();
    int removed_everything = undo_all_changes(state);
    print_formatted("\n");
    report_cleanup_result(removed_everything);
    return removed_everything;
}

static int clean_leftover_partitions(void)
{
    LeftoverPartitions leftovers;
    if (!find_leftover_partitions(&leftovers)) return 0;
    if (!leftovers.count) {
        print_note(COLOR_GREEN, "•", "Nothing to clean up. No earlier setup was found.");
        return 1;
    }
    print_formatted("\n");
    show_leftover_partitions(&leftovers);
    confirm_cleanup();
    int removed_everything = remove_leftover_partitions(&leftovers);
    print_formatted("\n");
    report_cleanup_result(removed_everything);
    return removed_everything;
}

int run_cleanup(void)
{
    InstallerState state;

    print_section_header(0, "CLEANUP");
    int removed_everything = load_installer_state(&state) ? clean_recorded_setup(&state) : clean_leftover_partitions();
    wait_for_enter_to_exit();
    return removed_everything ? 0 : 1;
}
