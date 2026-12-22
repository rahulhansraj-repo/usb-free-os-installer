#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "console/console_input.h"
#include "installer/workflows/cleanup_workflow.h"
#include "installer/installer_screens.h"
#include "installer/workflows/installer_workflow.h"
#include "system/system_information.h"

#define HANDOVER_MESSAGE_MILLISECONDS 1500

static int is_cleanup_requested(int argument_count, char **arguments)
{
    if (argument_count < 2) return 0;
    return _stricmp(arguments[1], "--cleanup") == 0 || _stricmp(arguments[1], "/cleanup") == 0;
}

static int request_administrator_rights(int cleanup_requested)
{
    print_formatted("\n");
    begin_task("Requesting administrator rights");
    int restarted = restart_as_administrator(cleanup_requested ? "--cleanup" : NULL);
    finish_task(restarted);
    if (restarted) {
        print_note(COLOR_DIM, "└─", "The installer continues in the new window.");
        Sleep(HANDOVER_MESSAGE_MILLISECONDS);
        return 0;
    }
    print_note(COLOR_RED, "×", "Right-click the app and choose Run as administrator.");
    wait_for_enter_to_exit();
    return 1;
}

int main(int argument_count, char **arguments)
{
    int cleanup_requested = is_cleanup_requested(argument_count, arguments);
    int is_administrator = is_running_as_administrator();

    initialize_console();
    SetConsoleTitleA(APPLICATION_TITLE);
    show_banner(is_administrator);

    if (!is_administrator) return request_administrator_rights(cleanup_requested);
    if (cleanup_requested) return run_cleanup();
    return run_installer();
}
