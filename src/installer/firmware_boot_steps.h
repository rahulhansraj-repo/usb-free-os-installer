/*
 * Boot setup shared by the Linux modules (Ubuntu, Kali): a firmware boot
 * entry armed with BootNext.
 */
#ifndef FIRMWARE_BOOT_STEPS_H
#define FIRMWARE_BOOT_STEPS_H

#include "installer/installer_state.h"

/* Shows its own task rows. */
int  configure_firmware_boot(InstallerState *state);

/* Silent; used when undoing. */
void remove_firmware_boot_entries(InstallerState *state);

#endif
