#ifndef FIRMWARE_BOOT_STEPS_H
#define FIRMWARE_BOOT_STEPS_H

#include "installer/installer_state.h"

int  configure_firmware_boot(InstallerState *state);

void remove_firmware_boot_entries(InstallerState *state);

#endif
