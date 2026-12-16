#ifndef PARTITION_LAYOUT_H
#define PARTITION_LAYOUT_H

#include "installer/iso_image.h"

typedef struct {
    char setup_drive;
    unsigned long long setup_gigabytes;
    char data_drive;
    unsigned long long data_gigabytes;
} PartitionLayout;

void plan_partition_sizes(const IsoImage *iso, PartitionLayout *layout);
unsigned long long total_layout_gigabytes(const PartitionLayout *layout);

int assign_partition_letters(PartitionLayout *layout);

#endif
