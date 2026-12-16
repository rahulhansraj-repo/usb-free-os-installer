#ifndef WINDOWS_BOOT_MANAGER_H
#define WINDOWS_BOOT_MANAGER_H

#include <stddef.h>

int  create_windows_ramdisk_entry(const char *os_name, char setup_drive,
                                  char *entry, size_t entry_capacity, char *error);
int  create_windows_setup_entry(const char *os_name, char setup_drive, const char *ramdisk_entry,
                                char *entry, size_t entry_capacity, char *error);

int  set_windows_one_time_boot(const char *entry, char *error);
int  is_windows_one_time_boot_set(const char *entry);
void clear_windows_one_time_boot(void);

#endif
