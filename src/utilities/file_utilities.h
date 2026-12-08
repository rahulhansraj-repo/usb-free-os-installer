/*
 * Small file system checks and whole-file reading and writing.
 */
#ifndef FILE_UTILITIES_H
#define FILE_UTILITIES_H

#include <stddef.h>

int file_exists(const char *path);
int folder_exists(const char *path);

/* relative_path is relative to the drive root, e.g. "sources\\boot.wim". */
int drive_has_file(char drive_letter, const char *relative_path);
int drive_has_folder(char drive_letter, const char *relative_path);

/* read_text_file returns 0 if the file is missing or larger than capacity. */
int read_text_file(const char *path, char *text, size_t capacity);
int write_text_file(const char *path, const char *text);

#endif
