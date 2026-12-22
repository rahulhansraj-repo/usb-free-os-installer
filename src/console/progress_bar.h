#ifndef PROGRESS_BAR_H
#define PROGRESS_BAR_H

#include "system/files/file_copier.h"

void draw_copy_progress_bar(const CopyProgress *progress);
void draw_copy_progress_bar_now(const CopyProgress *progress);
void clear_progress_bar(void);

#endif
