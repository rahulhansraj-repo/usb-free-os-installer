/*
 * The boot setup task rows for Windows: RAM disk + WinPE entry, armed
 * with a one-time boot in Windows Boot Manager.
 */
#ifndef WINDOWS_BOOT_STEPS_H
#define WINDOWS_BOOT_STEPS_H

#include "installer/installer_state.h"

int configure_windows_boot(InstallerState *state);

#endif
