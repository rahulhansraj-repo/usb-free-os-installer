/*
 * Generic bcdedit helpers shared by every operating system module.
 * Every "error" buffer must hold MESSAGE_CAPACITY characters; it may be
 * NULL when the result does not matter.
 */
#ifndef BOOT_CONFIGURATION_H
#define BOOT_CONFIGURATION_H

#include <stddef.h>

int         run_bcdedit(char *error, const char *format, ...);

/* Runs a bcdedit command that creates an entry and returns its identifier. */
int         create_bcdedit_entry(char *entry, size_t entry_capacity, char *error, const char *format, ...);

/* Output of the most recent bcdedit command. */
const char *get_bcdedit_output(void);

void        build_boot_backup_path(char system_drive, char *path, size_t capacity);
int         backup_boot_configuration(const char *backup_path, char *error);
void        delete_boot_entry(const char *entry);

#endif
