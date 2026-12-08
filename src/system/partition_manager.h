/*
 * Shrinks drives and creates or removes the setup partition.
 * Every "error" buffer must hold MESSAGE_CAPACITY characters.
 */
#ifndef PARTITION_MANAGER_H
#define PARTITION_MANAGER_H

typedef struct {
    char source_drive;              /* drive that gives up the space      */
    char setup_drive;               /* letter for the new partition       */
    const char *label;              /* volume label, e.g. "WIN11_SETUP"   */
    const char *file_system;        /* "NTFS" or "FAT32"                  */
    unsigned long long size_bytes;
} PartitionPlan;

int query_maximum_shrink_bytes(char drive_letter, unsigned long long *maximum_bytes, char *error);

/* Shrinks the source drive and creates + formats the setup partition
 * right behind it. On failure the shrink is undone; *source_restored
 * tells whether that worked. */
int create_setup_partition(const PartitionPlan *plan, char *error, int *source_restored);

/* Deletes the setup partition and gives its space back to the source drive. */
int remove_setup_partition(char setup_drive, char source_drive, char *error);

int volume_has_label(char drive_letter, const char *label);

#endif
