#ifndef FEDORA_BOOT_ENTRIES_H
#define FEDORA_BOOT_ENTRIES_H

#include <stddef.h>

int read_fedora_media_label(char drive_letter, char *label, size_t capacity);

int adapt_fedora_boot_entries(char setup_drive, const char *setup_label, char *error);

#endif
