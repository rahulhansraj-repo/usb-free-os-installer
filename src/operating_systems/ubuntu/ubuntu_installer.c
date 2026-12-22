#include "common.h"
#include "installer/steps/firmware_boot_steps.h"
#include "installer/installer_state.h"
#include "installer/iso_image.h"
#include "operating_systems/ubuntu/ubuntu_installer.h"
#include "operating_systems/ubuntu/ubuntu_iso.h"
#include "operating_systems/ubuntu/ubuntu_setup_files.h"

static const char *const UBUNTU_PARTITION_LABELS[] = { "UBUNTU_LIVE", NULL };

static void build_ubuntu_partition_label(const IsoImage *iso, char *label, size_t capacity)
{
    (void)iso;
    snprintf(label, capacity, "UBUNTU_LIVE");
}

static void build_ubuntu_final_tips(const InstallerState *state, char *first_tip, char *second_tip, size_t capacity)
{
    snprintf(first_tip, capacity, "Only the next restart opens %s.", state->os_name);
    snprintf(second_tip, capacity, "Pick Install alongside; keep the %s drive.", state->setup_label);
}

const OperatingSystemInstaller UBUNTU_INSTALLER = {
    .family_key            = "ubuntu",
    .file_system           = "FAT32",
    .partition_labels      = UBUNTU_PARTITION_LABELS,
    .recognizes_iso        = recognizes_ubuntu_iso,
    .read_iso_details      = read_ubuntu_iso_details,
    .has_all_setup_files   = has_all_ubuntu_setup_files,
    .build_partition_label = build_ubuntu_partition_label,
    .configure_boot        = configure_firmware_boot,
    .remove_boot_entries   = remove_firmware_boot_entries,
    .build_final_tips      = build_ubuntu_final_tips,
};
