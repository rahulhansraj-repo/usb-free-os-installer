/*
 * What the installer changed, saved to disk so it can be undone later
 * with --cleanup.
 */
#ifndef INSTALLER_STATE_H
#define INSTALLER_STATE_H

#include "common.h"

typedef struct InstallerState {
    char family[16];            /* operating system module, e.g. "ubuntu" */
    char source_drive;          /* drive that was shrunk                   */
    char setup_drive;           /* setup partition letter, 0 = none yet    */
    char setup_label[33];
    char data_drive;            /* large-file partition letter, 0 = none   */
    char data_label[33];
    char ramdisk_entry[40];     /* Windows only: RAM disk options entry    */
    char setup_entry[40];       /* the one-time boot entry                 */
    int  bitlocker_suspended;
    char backup_path[MAX_PATH]; /* boot configuration backup file          */
    char os_name[32];
} InstallerState;

void save_installer_state(const InstallerState *state);
int  load_installer_state(InstallerState *state);
void delete_installer_state(void);

#endif
