#ifndef SYSTEM_INFORMATION_H
#define SYSTEM_INFORMATION_H

int         is_running_as_administrator(void);
int         restart_as_administrator(const char *arguments);
char        get_system_drive_letter(void);
int         is_uefi_firmware(void);
int         is_secure_boot_enabled(void);

int         is_running_on_battery(int *charge_percent);

const char *get_required_boot_file(void);

void        set_cancel_key_blocked(int blocked);

void        restart_computer(void);

#endif
