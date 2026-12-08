/*
 * Facts about this PC and process-level actions.
 */
#ifndef SYSTEM_INFORMATION_H
#define SYSTEM_INFORMATION_H

int         is_running_as_administrator(void);
int         restart_as_administrator(const char *arguments);
char        get_system_drive_letter(void);
int         is_uefi_firmware(void);
int         is_secure_boot_enabled(void);

/* The file this PC's firmware starts from, relative to a drive root. */
const char *get_required_boot_file(void);

/* Blocks Ctrl+C for this process and the tools it starts. */
void        set_cancel_key_blocked(int blocked);

void        restart_computer(void);

#endif
