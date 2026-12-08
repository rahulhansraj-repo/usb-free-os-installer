/*
 * Plans the partitions the installer will create: always a setup
 * partition, plus a large-file partition when the ISO has files too big
 * for FAT32 and the operating system module allows one.
 */
#ifndef PARTITION_LAYOUT_H
#define PARTITION_LAYOUT_H

#include "installer/iso_image.h"

typedef struct {
    char setup_drive;
    unsigned long long setup_gigabytes;
    char data_drive;                    /* 0 when there is no large-file partition */
    unsigned long long data_gigabytes;
} PartitionLayout;

void plan_partition_sizes(const IsoImage *iso, PartitionLayout *layout);
unsigned long long total_layout_gigabytes(const PartitionLayout *layout);

/* Returns 0 when there are not enough free drive letters. */
int assign_partition_letters(PartitionLayout *layout);

#endif
