/*
 * Step 3 tasks that prepare the setup partition and boot entry. Each
 * returns 1 on success and handles its own failure message and undo.
 */
#ifndef PREPARATION_STEPS_H
#define PREPARATION_STEPS_H

#include "installer/installer_state.h"
#include "installer/iso_image.h"
#include "installer/operating_system_installer.h"
#include "installer/partition_layout.h"

int pause_bitlocker_step(InstallerState *state);
int create_partition_step(InstallerState *state, const OperatingSystemInstaller *installer,
                          const PartitionLayout *layout);

/* Does nothing when the layout has no large-file partition. */
int create_data_partition_step(InstallerState *state, const OperatingSystemInstaller *installer,
                               const PartitionLayout *layout);

int copy_files_step(InstallerState *state, const IsoImage *iso);
int verify_files_step(InstallerState *state, const OperatingSystemInstaller *installer);
int adapt_copied_files_step(InstallerState *state, const OperatingSystemInstaller *installer);
int configure_boot_step(InstallerState *state, const OperatingSystemInstaller *installer);

#endif
