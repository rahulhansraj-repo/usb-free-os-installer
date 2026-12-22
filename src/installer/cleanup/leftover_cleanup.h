#ifndef LEFTOVER_CLEANUP_H
#define LEFTOVER_CLEANUP_H

#include "system/disk/labeled_partitions.h"

#define MAXIMUM_LEFTOVER_PARTITIONS 16

typedef struct {
    LabeledPartition partitions[MAXIMUM_LEFTOVER_PARTITIONS];
    int count;
} LeftoverPartitions;

int  find_leftover_partitions(LeftoverPartitions *leftovers);

void show_leftover_partitions(const LeftoverPartitions *leftovers);

int  remove_leftover_partitions(const LeftoverPartitions *leftovers);

#endif
