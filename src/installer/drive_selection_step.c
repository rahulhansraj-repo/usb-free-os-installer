#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "console/console_input.h"
#include "installer/drive_selection_step.h"
#include "installer/installer_exit.h"
#include "installer/installer_screens.h"
#include "installer/installer_settings.h"
#include "system/drive_list.h"
#include "system/partition_manager.h"
#include "utilities/text_utilities.h"

#define MAXIMUM_DRIVES 26

static const DriveInformation *parse_drive_answer(const char *answer, const DriveInformation *drives, int count)
{
    if (!answer[0] || (answer[1] && answer[1] != ':')) return NULL;
    return find_drive_by_letter(drives, count, (char)toupper((unsigned char)answer[0]));
}

static int check_drive_suitable(const DriveInformation *drive, unsigned long long partition_gigabytes, char *reason)
{
    unsigned long long needed_gigabytes = partition_gigabytes + KEEP_FREE_GIGABYTES;
    if (_stricmp(drive->file_system, "NTFS") != 0) {
        snprintf(reason, MESSAGE_CAPACITY, "%c: is %s. Only NTFS drives can be used.", drive->letter, drive->file_system);
        return 0;
    }
    if (drive->free_bytes < needed_gigabytes * BYTES_PER_GIBIBYTE) {
        snprintf(reason, MESSAGE_CAPACITY, "%c: has %.1f GB free. It needs %llu GB free.",
                 drive->letter, bytes_to_gigabytes(drive->free_bytes), needed_gigabytes);
        return 0;
    }
    return 1;
}

static void report_shrink_too_small(char drive_letter, unsigned long long maximum_shrink_bytes)
{
    print_note(COLOR_RED, "×", "%c: can only give %.1f GB right now.",
               drive_letter, bytes_to_gigabytes(maximum_shrink_bytes));
    print_note(COLOR_YELLOW, "!", "Run Disk Cleanup or restart, then try again.");
}

static int check_drive_can_shrink(char drive_letter, unsigned long long partition_gigabytes)
{
    char error[MESSAGE_CAPACITY];
    unsigned long long maximum_shrink_bytes = 0;

    begin_task("Checking drive %c:", drive_letter);
    int queried = query_maximum_shrink_bytes(drive_letter, &maximum_shrink_bytes, error);
    int enough_space = queried && maximum_shrink_bytes >= partition_gigabytes * BYTES_PER_GIBIBYTE;
    finish_task(enough_space);

    if (!queried) print_note(COLOR_RED, "×", "%s", error);
    else if (!enough_space) report_shrink_too_small(drive_letter, maximum_shrink_bytes);
    return enough_space;
}

/* Returns the drive letter, or 0 when the answer cannot be used. */
static char ask_for_drive_letter(const DriveInformation *drives, int count, unsigned long long partition_gigabytes)
{
    char answer[32], reason[MESSAGE_CAPACITY];
    read_answer("Drive letter: ", answer, sizeof answer);
    print_formatted("\n");

    const DriveInformation *drive = parse_drive_answer(answer, drives, count);
    if (!drive) {
        print_note(COLOR_RED, "×", "\"%s\" is not one of the drives listed.", answer);
        return 0;
    }
    if (!check_drive_suitable(drive, partition_gigabytes, reason)) {
        print_note(COLOR_RED, "×", "%s", reason);
        return 0;
    }
    return check_drive_can_shrink(drive->letter, partition_gigabytes) ? drive->letter : 0;
}

char select_drive_step(unsigned long long partition_gigabytes, IsoImage *iso)
{
    DriveInformation drives[MAXIMUM_DRIVES];
    int count = list_fixed_drives(drives, MAXIMUM_DRIVES);

    print_section_header(2, "SELECT DRIVE");
    if (!count) {
        print_note(COLOR_RED, "×", "No fixed drives were found on this PC.");
        stop_and_close_installer(iso);
    }
    show_drive_table(drives, count);
    print_formatted("\n");
    print_note(COLOR_DIM, "•", "Setup needs %llu GB, taken from the drive you pick.", partition_gigabytes);

    for (;;) {
        char drive_letter = ask_for_drive_letter(drives, count, partition_gigabytes);
        if (drive_letter) return drive_letter;
        print_formatted("\n");
        if (!ask_yes_or_no("Try again? (y/n): ")) stop_and_close_installer(iso);
    }
}
