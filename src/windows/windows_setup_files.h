#ifndef WINDOWS_SETUP_FILES_H
#define WINDOWS_SETUP_FILES_H

#include <stddef.h>

int find_windows_install_image(char drive_letter, char *path, size_t capacity);

int has_all_windows_setup_files(char drive_letter, char *missing_file, size_t capacity);

#endif
