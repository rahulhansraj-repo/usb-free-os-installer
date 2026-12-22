#ifndef LABELED_PARTITIONS_H
#define LABELED_PARTITIONS_H

typedef struct {
    int  disk_number;
    int  partition_number;
    char drive_letter;
    char label[33];
    unsigned long long size_bytes;
} LabeledPartition;

int list_labeled_partitions(LabeledPartition *partitions, int maximum);

int parse_labeled_partitions(const char *listing, LabeledPartition *partitions, int maximum);

int remove_labeled_partition(const LabeledPartition *partition, char *grown_drive, char *error);

#endif
