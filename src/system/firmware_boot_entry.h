/*
 * UEFI firmware boot entries, used for Linux systems that Windows Boot
 * Manager cannot start.
 *
 * The entry lives in the firmware's own boot list ({fwbootmgr}) and points
 * at the EFI loader on the FAT32 setup partition. It is armed with
 * BootNext (bcdedit /set {fwbootmgr} bootsequence), which the firmware
 * uses once and then clears; the normal boot order is never changed.
 * Every "error" buffer must hold MESSAGE_CAPACITY characters.
 */
#ifndef FIRMWARE_BOOT_ENTRY_H
#define FIRMWARE_BOOT_ENTRY_H

#include <stddef.h>

/* Fills "entry" as soon as it exists, even if a later setting fails. */
int  create_firmware_boot_entry(const char *os_name, char setup_drive,
                                char *entry, size_t entry_capacity, char *error);

int  set_firmware_one_time_boot(const char *entry, char *error);
int  is_firmware_one_time_boot_set(const char *entry);
void clear_firmware_one_time_boot(void);

#endif
