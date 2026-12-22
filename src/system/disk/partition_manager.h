#ifndef PARTITION_MANAGER_H
#define PARTITION_MANAGER_H

typedef struct {
    char source_drive;
    char setup_drive;
    const char *label;
    const char *file_system;
    unsigned long long size_bytes;
} PartitionPlan;

int query_maximum_shrink_bytes(char drive_letter, unsigned long long *maximum_bytes, char *error);

int create_setup_partition(const PartitionPlan *plan, char *error, int *source_restored);

int remove_setup_partition(char setup_drive, char source_drive, char *error);

int volume_has_label(char drive_letter, const char *label);

#endif
