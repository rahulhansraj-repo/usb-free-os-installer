/*
 * Files the Ubuntu live system needs to boot, on the mounted ISO or the
 * setup partition.
 */
#ifndef UBUNTU_SETUP_FILES_H
#define UBUNTU_SETUP_FILES_H

#include <stddef.h>

/* Returns 1 if all files exist; otherwise names the first missing one. */
int has_all_ubuntu_setup_files(char drive_letter, char *missing_file, size_t capacity);

#endif
