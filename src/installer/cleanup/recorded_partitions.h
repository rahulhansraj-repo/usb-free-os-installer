#ifndef RECORDED_PARTITIONS_H
#define RECORDED_PARTITIONS_H

#include "installer/installer_state.h"
#include "system/disk/labeled_partitions.h"

int update_recorded_partitions(InstallerState *state);

void match_recorded_partitions(InstallerState *state, const LabeledPartition *partitions, int count);

int clear_outdated_record(InstallerState *state);

#endif
