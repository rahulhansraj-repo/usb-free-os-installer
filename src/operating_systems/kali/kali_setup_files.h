#ifndef KALI_SETUP_FILES_H
#define KALI_SETUP_FILES_H

#include <stddef.h>

#define KALI_LIVE_FILESYSTEM "live\\filesystem.squashfs"

int has_all_kali_setup_files(char drive_letter, char *missing_file, size_t capacity);

#endif
