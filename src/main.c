/*
 * USB-Free OS Installer
 * ---------------------
 * Starts Windows 10 / 11 Setup, or the Ubuntu, Kali Linux or Arch Linux
 * live system, from a partition on the internal disk, so no USB stick is
 * needed. The setup
 * entry is armed with a one-time boot, so a failed attempt just needs a
 * restart.
 *
 * Source layout
 *   src/console/    screen output and keyboard input
 *   src/utilities/  text, file and command helpers
 *   src/system/     drives, partitions, BitLocker, bcdedit, file copying
 *   src/installer/  the shared install flow and the OS interface
 *   src/windows/    everything specific to Windows ISOs
 *   src/ubuntu/     everything specific to Ubuntu ISOs
 *   src/kali/       everything specific to Kali Linux ISOs
 *   src/arch/       everything specific to Arch Linux ISOs
 *
 * Usage
 *   usb_free_os_installer.exe            run the installer
 *   usb_free_os_installer.exe --cleanup  remove the setup partition and boot entry
 *
 * Build: run build.bat
 */
#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "console/console_input.h"
#include "installer/cleanup_workflow.h"
#include "installer/installer_screens.h"
#include "installer/installer_workflow.h"
#include "system/system_information.h"

#define HANDOVER_MESSAGE_MILLISECONDS 1500

static int is_cleanup_requested(int argument_count, char **arguments)
{
    if (argument_count < 2) return 0;
    return _stricmp(arguments[1], "--cleanup") == 0 || _stricmp(arguments[1], "/cleanup") == 0;
}

/* Starts an elevated copy of this program and hands over to it. */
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
