#ifndef FILE_COMPARER_H
#define FILE_COMPARER_H

#include "system/files/file_copier.h"

int compare_folder_tree(const char *source, const CopyTargets *targets,
                        CopyProgress *progress, CopyProgressListener listener);

#endif
