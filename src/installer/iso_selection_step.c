#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "console/console_input.h"
#include "installer/iso_selection_step.h"
#include "installer/installer_exit.h"
#include "installer/installer_screens.h"
#include "installer/operating_system_installer.h"
#include "utilities/text_utilities.h"

static int identify_operating_system(IsoImage *iso, char *reason)
{
    iso->installer = find_installer_for_iso(iso->mount_letter);
    if (iso->installer) return 1;
    snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: not Windows, Ubuntu, Kali or Arch.");
    return 0;
}

static int open_operating_system_iso(const char *path, IsoImage *iso, char *reason)
{
    if (!validate_iso_path(path, iso, reason)) return 0;
    if (!mount_iso_image(iso, reason)) return 0;
    if (identify_operating_system(iso, reason) && iso->installer->read_iso_details(iso, reason)) return 1;
    unmount_iso_image(iso);
    return 0;
}

static void read_iso_path(char *path, size_t capacity)
{
    print_note(COLOR_DIM, "•", "Supported: Windows 10/11, Ubuntu, Kali Linux, Arch Linux.");
    print_note(COLOR_DIM, "•", "Drag the ISO file into this window, or type its path.");
    read_answer("ISO path: ", path, capacity);
    strip_surrounding_quotes(path);
    trim_whitespace(path);
    print_formatted("\n");
}

static int try_open_iso_once(IsoImage *iso)
{
    char path[MAX_PATH + 16], reason[MESSAGE_CAPACITY];
    memset(iso, 0, sizeof *iso);
    read_iso_path(path, sizeof path);

    begin_task("Reading ISO file");
    int opened = open_operating_system_iso(path, iso, reason);
    finish_task(opened);
    if (opened) show_detected_operating_system(iso);
    else print_note(COLOR_RED, "×", "%s", reason);
    return opened;
}

void select_iso_step(IsoImage *iso)
{
    print_section_header(1, "SELECT ISO");
    while (!try_open_iso_once(iso)) {
        print_formatted("\n");
        if (!ask_yes_or_no("Try again? (y/n): ")) stop_and_close_installer(NULL);
        print_formatted("\n");
    }
}
