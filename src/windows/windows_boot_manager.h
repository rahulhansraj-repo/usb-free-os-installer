/*
 * Windows Boot Manager entries that start Windows Setup (WinPE) from a
 * RAM disk. Every "error" buffer must hold MESSAGE_CAPACITY characters.
 */
#ifndef WINDOWS_BOOT_MANAGER_H
#define WINDOWS_BOOT_MANAGER_H

#include <stddef.h>

/* Both fill "entry" as soon as the entry exists, even if a later setting
 * fails, so it can still be removed. */
int  create_windows_ramdisk_entry(const char *os_name, char setup_drive,
                                  char *entry, size_t entry_capacity, char *error);
int  create_windows_setup_entry(const char *os_name, char setup_drive, const char *ramdisk_entry,
                                char *entry, size_t entry_capacity, char *error);

/* One-time boot in Windows Boot Manager (bcdedit /bootsequence). */
int  set_windows_one_time_boot(const char *entry, char *error);
int  is_windows_one_time_boot_set(const char *entry);
void clear_windows_one_time_boot(void);

#endif
