/*
 * Backs up the boot configuration before any operating system module
 * changes it.
 */
#ifndef BOOT_BACKUP_STEP_H
#define BOOT_BACKUP_STEP_H

#include "installer/installer_state.h"

int backup_boot_step(InstallerState *state);

#endif
