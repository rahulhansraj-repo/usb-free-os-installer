#ifndef ARCH_SETUP_FILES_H
#define ARCH_SETUP_FILES_H

#include <stddef.h>

#define ARCH_ROOT_FILESYSTEM "arch\\x86_64\\airootfs.sfs"

int has_all_arch_setup_files(char drive_letter, char *missing_file, size_t capacity);

#endif
