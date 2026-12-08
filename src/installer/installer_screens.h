/*
 * Full screens and panels shown by the installer.
 */
#ifndef INSTALLER_SCREENS_H
#define INSTALLER_SCREENS_H

#include "installer/installer_state.h"
#include "installer/iso_image.h"
#include "installer/partition_layout.h"
#include "system/drive_list.h"

void show_banner(int is_administrator);
void show_detected_operating_system(const IsoImage *iso);
void show_drive_table(const DriveInformation *drives, int count);
void show_summary(const IsoImage *iso, const InstallerState *state, const PartitionLayout *layout);
void show_final_screen(const char *os_name, const char *first_tip, const char *second_tip);
void show_cleanup_summary(const InstallerState *state);

#endif
