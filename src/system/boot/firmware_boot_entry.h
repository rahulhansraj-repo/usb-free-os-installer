#ifndef FIRMWARE_BOOT_ENTRY_H
#define FIRMWARE_BOOT_ENTRY_H

#include <stddef.h>

int  create_firmware_boot_entry(const char *os_name, char setup_drive,
                                char *entry, size_t entry_capacity, char *error);

int  set_firmware_one_time_boot(const char *entry, char *error);
int  is_firmware_one_time_boot_set(const char *entry);
void clear_firmware_one_time_boot(void);

#endif
