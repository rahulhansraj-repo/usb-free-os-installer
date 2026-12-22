#include "common.h"
#include "console/console_box.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "installer/cleanup/leftover_cleanup.h"
#include "operating_systems/operating_system_installer.h"
#include "system/boot/boot_configuration.h"
#include "system/system_information.h"
#include "utilities/text_utilities.h"

#define MAXIMUM_LISTED_PARTITIONS 64
#define MAXIMUM_ENTRIES_PER_DRIVE 8

static void keep_installer_partitions(const LabeledPartition *listed, int count, LeftoverPartitions *leftovers)
{
    leftovers->count = 0;
    for (int index = 0; index < count && leftovers->count < MAXIMUM_LEFTOVER_PARTITIONS; index++)
        if (is_installer_partition_label(listed[index].label))
            leftovers->partitions[leftovers->count++] = listed[index];
}

int find_leftover_partitions(LeftoverPartitions *leftovers)
{
    LabeledPartition listed[MAXIMUM_LISTED_PARTITIONS];
    begin_task("Looking for earlier setups");
    int count = list_labeled_partitions(listed, MAXIMUM_LISTED_PARTITIONS);
    keep_installer_partitions(listed, count, leftovers);
    finish_task(count >= 0);
    if (count < 0) print_note(COLOR_YELLOW, "!", "Windows could not list the partitions.");
    return count >= 0;
}

void show_leftover_partitions(const LeftoverPartitions *leftovers)
{
    print_box_top("Leftover setup partitions");
    for (int index = 0; index < leftovers->count; index++) {
        const LabeledPartition *partition = &leftovers->partitions[index];
        char drive[12] = "No letter";
        if (partition->drive_letter) snprintf(drive, sizeof drive, "%c:", partition->drive_letter);
        print_box_key_value(drive, "%-14s %6.1f GB   (disk %d)", partition->label,
                            bytes_to_gigabytes(partition->size_bytes), partition->disk_number);
    }
    print_box_bottom();
}

static void remove_boot_entries_of_drive(char drive_letter)
{
    char entries[MAXIMUM_ENTRIES_PER_DRIVE][BOOT_ENTRY_CAPACITY];
    if (!drive_letter || !run_bcdedit(NULL, "/enum all")) return;
    int count = find_boot_entries_of_drive(get_bcdedit_output(), drive_letter, entries, MAXIMUM_ENTRIES_PER_DRIVE);
    for (int index = 0; index < count; index++) delete_boot_entry(entries[index]);
}

static void report_returned_space(char grown_drive)
{
    if (grown_drive) print_note(COLOR_DIM, "└─", "The space was given back to %c:", grown_drive);
    else print_note(COLOR_DIM, "└─", "The space is now unallocated on the disk.");
}

static int remove_leftover_partition(const LabeledPartition *partition)
{
    char error[MESSAGE_CAPACITY], grown_drive = 0;

    begin_task("Removing %s", partition->label);
    remove_boot_entries_of_drive(partition->drive_letter);
    int removed = remove_labeled_partition(partition, &grown_drive, error);
    finish_task(removed);
    if (removed) report_returned_space(grown_drive);
    else print_note(COLOR_RED, "×", "%s", error);
    return removed;
}

int remove_leftover_partitions(const LeftoverPartitions *leftovers)
{
    int all_removed = 1;
    set_cancel_key_blocked(1);
    for (int index = 0; index < leftovers->count; index++)
        if (!remove_leftover_partition(&leftovers->partitions[index])) all_removed = 0;
    set_cancel_key_blocked(0);
    return all_removed;
}
