#ifndef BOOT_FILE_ADAPTER_H
#define BOOT_FILE_ADAPTER_H

#include <stddef.h>

#define BOOT_FILE_CAPACITY (64 * 1024)

typedef int (*BootFileRewriter)(const char *text, const char *setup_label, char *output, size_t capacity);

int adapt_boot_files(char setup_drive, const char *setup_label, const char *const *folders, size_t folder_count,
                     BootFileRewriter rewrite, char *error);

#endif
