#ifndef FILE_COPIER_H
#define FILE_COPIER_H

#include "common.h"

typedef struct {
    unsigned long long total_bytes;
    unsigned long long copied_bytes;
    unsigned long long finished_files_bytes;
    unsigned int copied_files;
    ULONGLONG start_tick;
    char error[MAX_PATH + 64];
} CopyProgress;

typedef void (*CopyProgressListener)(const CopyProgress *progress);

#define FAT32_MAXIMUM_FILE_BYTES 4294967295ULL

typedef struct {
    const char *destination;
    const char *large_file_destination;
    unsigned long long large_file_threshold;
} CopyTargets;

const char *select_copy_destination(const CopyTargets *targets, unsigned long long size);

unsigned long long calculate_folder_size(const char *folder);
unsigned long long find_largest_file_size(const char *folder);

void measure_folder_by_file_size(const char *folder, unsigned long long threshold,
                                 unsigned long long *small_files_bytes, unsigned long long *large_files_bytes);

void start_copy_progress(CopyProgress *progress, unsigned long long total_bytes);
int  copy_folder_tree(const char *source, const CopyTargets *targets,
                      CopyProgress *progress, CopyProgressListener listener);

#endif
