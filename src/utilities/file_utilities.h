#ifndef FILE_UTILITIES_H
#define FILE_UTILITIES_H

#include <stddef.h>

int file_exists(const char *path);
int folder_exists(const char *path);

int drive_has_file(char drive_letter, const char *relative_path);
int drive_has_folder(char drive_letter, const char *relative_path);

int drive_has_all_files(char drive_letter, const char *const *relative_paths, size_t count,
                        char *missing_file, size_t capacity);

int read_text_file(const char *path, char *text, size_t capacity);
int write_text_file(const char *path, const char *text);

#endif
