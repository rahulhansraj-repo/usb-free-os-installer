#ifndef LINUX_LIVE_MEDIA_H
#define LINUX_LIVE_MEDIA_H

#include <stddef.h>

int read_disk_information(char drive_letter, char *text, size_t capacity);

void build_live_media_details(const char *disk_information, char *details, size_t capacity);

int fits_on_fat32(char drive_letter);

int check_unsigned_linux_firmware(const char *distribution_name, char *reason);

#endif
