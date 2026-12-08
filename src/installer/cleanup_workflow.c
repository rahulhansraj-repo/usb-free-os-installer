#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "console/console_input.h"
#include "installer/cleanup_workflow.h"
#include "installer/installer_exit.h"
#include "installer/installer_rollback.h"
#include "installer/installer_screens.h"
#include "installer/installer_state.h"

static void report_cleanup_result(int removed_everything)
{
    if (removed_everything) print_note(COLOR_GREEN, "•", "Cleanup finished. Everything was removed.");
    else print_note(COLOR_YELLOW, "!", "Cleanup finished with warnings (see above).");
}

int run_cleanup(void)
{
    InstallerState state;

    print_section_header(0, "CLEANUP");
    if (!load_installer_state(&state)) {
        print_note(COLOR_GREEN, "•", "Nothing to clean up. No earlier setup was found.");
        wait_for_enter_to_exit();
        return 0;
    }

    show_cleanup_summary(&state);
    print_formatted("\n");
    if (!ask_yes_or_no("Type (y/n)  y = remove  n = stop and close: ")) stop_and_close_installer(NULL);
    print_formatted("\n");

    int removed_everything = undo_all_changes(&state);
    print_formatted("\n");
    report_cleanup_result(removed_everything);
    wait_for_enter_to_exit();
    return removed_everything ? 0 : 1;
}
