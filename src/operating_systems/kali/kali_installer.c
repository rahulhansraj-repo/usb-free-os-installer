#include "common.h"
#include "installer/steps/firmware_boot_steps.h"
#include "installer/installer_state.h"
#include "installer/iso_image.h"
#include "operating_systems/kali/kali_installer.h"
#include "operating_systems/kali/kali_iso.h"
#include "operating_systems/kali/kali_setup_files.h"

static const char *const KALI_PARTITION_LABELS[] = { "KALI_LIVE", "KALI_DATA", NULL };

static void build_kali_partition_label(const IsoImage *iso, char *label, size_t capacity)
{
    (void)iso;
    snprintf(label, capacity, "KALI_LIVE");
}

static void build_kali_final_tips(const InstallerState *state, char *first_tip, char *second_tip, size_t capacity)
{
    snprintf(first_tip, capacity, "Only the next restart opens %s.", state->os_name);
    if (state->data_drive)
        snprintf(second_tip, capacity, "Keep the %s and %s drives.", state->setup_label, state->data_label);
    else
        snprintf(second_tip, capacity, "Choose Live or Install; keep the %s drive.", state->setup_label);
}

const OperatingSystemInstaller KALI_INSTALLER = {
    .family_key            = "kali",
    .file_system           = "FAT32",
    .large_file_system     = "NTFS",
    .large_file_label      = "KALI_DATA",
    .partition_labels      = KALI_PARTITION_LABELS,
    .recognizes_iso        = recognizes_kali_iso,
    .read_iso_details      = read_kali_iso_details,
    .has_all_setup_files   = has_all_kali_setup_files,
    .build_partition_label = build_kali_partition_label,
    .configure_boot        = configure_firmware_boot,
    .remove_boot_entries   = remove_firmware_boot_entries,
    .build_final_tips      = build_kali_final_tips,
};
