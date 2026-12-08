/*
 * Files the Kali Linux live system needs on the setup (FAT32) partition.
 *
 * live\filesystem.squashfs is checked separately on the ISO: when it is
 * over 4 GB it is copied to the NTFS data partition instead, where Kali's
 * live-boot finds it by searching every partition.
 */
#ifndef KALI_SETUP_FILES_H
#define KALI_SETUP_FILES_H

#include <stddef.h>

#define KALI_LIVE_FILESYSTEM "live\\filesystem.squashfs"

/* Returns 1 if all files exist; otherwise names the first missing one. */
int has_all_kali_setup_files(char drive_letter, char *missing_file, size_t capacity);

#endif
