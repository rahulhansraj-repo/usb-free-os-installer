/*
 * Draws the file copy progress bar on one line.
 */
#ifndef PROGRESS_BAR_H
#define PROGRESS_BAR_H

#include "system/file_copier.h"

/* Redraws at most every 100 ms; usable as a CopyProgressListener. */
void draw_copy_progress_bar(const CopyProgress *progress);
void draw_copy_progress_bar_now(const CopyProgress *progress);
void clear_progress_bar(void);

#endif
