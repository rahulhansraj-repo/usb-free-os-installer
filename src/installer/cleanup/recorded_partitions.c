#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "installer/cleanup/installer_rollback.h"
#include "installer/cleanup/recorded_partitions.h"
#include "system/disk/drive_list.h"

#define MAXIMUM_LISTED_PARTITIONS 64

static char find_current_letter(char recorded_letter, const char *label,
                                const LabeledPartition *partitions, int count)
{
    char current_letter = 0;
    if (!recorded_letter) return 0;
    for (int index = 0; index < count; index++) {
        if (_stricmp(partitions[index].label, label) != 0) continue;
        if (partitions[index].drive_letter == recorded_letter) return recorded_letter;
        if (!current_letter) current_letter = partitions[index].drive_letter;
    }
    return current_letter;
}

void match_recorded_partitions(InstallerState *state, const LabeledPartition *partitions, int count)
{
    state->setup_drive = find_current_letter(state->setup_drive, state->setup_label, partitions, count);
    state->data_drive = find_current_letter(state->data_drive, state->data_label, partitions, count);
}

static void forget_partitions_without_source(InstallerState *state)
{
    if (drive_letter_exists(state->source_drive)) return;
    state->setup_drive = 0;
    state->data_drive = 0;
}

int update_recorded_partitions(InstallerState *state)
{
    LabeledPartition partitions[MAXIMUM_LISTED_PARTITIONS];
    begin_task("Checking the earlier setup");
    int count = list_labeled_partitions(partitions, MAXIMUM_LISTED_PARTITIONS);
    finish_task(count >= 0);
    if (count >= 0) {
        match_recorded_partitions(state, partitions, count);
        forget_partitions_without_source(state);
    }
    return state->setup_drive || state->data_drive;
}

int clear_outdated_record(InstallerState *state)
{
    int cleared = undo_all_changes(state);
    if (cleared) print_note(COLOR_DIM, "└─", "%s was removed earlier. Its old record is cleared.", state->setup_label);
    return cleared;
}
