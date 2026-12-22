#ifndef BOOT_CONFIGURATION_H
#define BOOT_CONFIGURATION_H

#include <stddef.h>

#define BOOT_ENTRY_CAPACITY 40

int         run_bcdedit(char *error, const char *format, ...);

int         create_bcdedit_entry(char *entry, size_t entry_capacity, char *error, const char *format, ...);

const char *get_bcdedit_output(void);

void        build_boot_backup_path(char system_drive, char *path, size_t capacity);
int         backup_boot_configuration(const char *backup_path, char *error);
void        delete_boot_entry(const char *entry);

int         find_boot_entries_of_drive(const char *listing, char drive_letter,
                                       char entries[][BOOT_ENTRY_CAPACITY], int maximum);

#endif
