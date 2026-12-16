#ifndef INSTALLER_STATE_H
#define INSTALLER_STATE_H

#include "common.h"

typedef struct InstallerState {
    char family[16];
    char source_drive;
    char setup_drive;
    char setup_label[33];
    char data_drive;
    char data_label[33];
    char ramdisk_entry[40];
    char setup_entry[40];
    int  bitlocker_suspended;
    char backup_path[MAX_PATH];
    char os_name[32];
} InstallerState;

void save_installer_state(const InstallerState *state);
int  load_installer_state(InstallerState *state);
void delete_installer_state(void);

#endif
