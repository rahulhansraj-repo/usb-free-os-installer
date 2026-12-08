/*
 * Undoes everything recorded in the installer state.
 */
#ifndef INSTALLER_ROLLBACK_H
#define INSTALLER_ROLLBACK_H

#include "installer/installer_state.h"

/* Returns 1 when the setup partition is gone (or never existed). */
int undo_all_changes(InstallerState *state);

#endif
