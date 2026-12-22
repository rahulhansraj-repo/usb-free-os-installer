#ifndef DEBIAN_SETUP_FILES_H
#define DEBIAN_SETUP_FILES_H

#include <stddef.h>

int has_all_debian_setup_files(char drive_letter, char *missing_file, size_t capacity);

#endif
