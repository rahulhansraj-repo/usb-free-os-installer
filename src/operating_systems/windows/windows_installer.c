#include "common.h"
#include "installer/installer_state.h"
#include "installer/iso_image.h"
#include "system/boot/boot_configuration.h"
#include "operating_systems/windows/windows_boot_manager.h"
#include "operating_systems/windows/windows_boot_steps.h"
#include "operating_systems/windows/windows_installer.h"
#include "operating_systems/windows/windows_iso.h"
#include "operating_systems/windows/windows_setup_files.h"

static const char *const WINDOWS_PARTITION_LABELS[] = { "WIN10_SETUP", "WIN11_SETUP", NULL };

static void build_windows_partition_label(const IsoImage *iso, char *label, size_t capacity)
{
    const char *version = strrchr(iso->os_name, ' ');
    snprintf(label, capacity, "WIN%s_SETUP", version ? version + 1 : "");
}

static void remove_windows_boot_entries(InstallerState *state)
{
    if (state->setup_entry[0]) {
        clear_windows_one_time_boot();
        delete_boot_entry(state->setup_entry);
        state->setup_entry[0] = 0;
    }
    if (state->ramdisk_entry[0]) {
        delete_boot_entry(state->ramdisk_entry);
        state->ramdisk_entry[0] = 0;
    }
}

static void build_windows_final_tips(const InstallerState *state, char *first_tip, char *second_tip, size_t capacity)
{
    snprintf(first_tip, capacity, "Only the next restart opens %s Setup.", state->os_name);
    snprintf(second_tip, capacity, "In Setup pick Custom, keep the %s drive.", state->setup_label);
}

const OperatingSystemInstaller WINDOWS_INSTALLER = {
    .family_key            = "windows",
    .file_system           = "NTFS",
    .partition_labels      = WINDOWS_PARTITION_LABELS,
    .recognizes_iso        = recognizes_windows_iso,
    .read_iso_details      = read_windows_iso_details,
    .has_all_setup_files   = has_all_windows_setup_files,
    .build_partition_label = build_windows_partition_label,
    .configure_boot        = configure_windows_boot,
    .remove_boot_entries   = remove_windows_boot_entries,
    .build_final_tips      = build_windows_final_tips,
};
