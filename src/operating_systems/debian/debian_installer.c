#include "common.h"
#include "operating_systems/debian/debian_installer.h"
#include "operating_systems/debian/debian_iso.h"
#include "operating_systems/debian/debian_setup_files.h"
#include "installer/steps/firmware_boot_steps.h"
#include "installer/installer_state.h"
#include "installer/iso_image.h"

#define DEBIAN_PARTITION_LABEL "DEBIAN_LIVE"
#define DEBIAN_DATA_LABEL      "DEBIAN_DATA"

static const char *const DEBIAN_PARTITION_LABELS[] = { DEBIAN_PARTITION_LABEL, DEBIAN_DATA_LABEL, NULL };

static void build_debian_partition_label(const IsoImage *iso, char *label, size_t capacity)
{
    (void)iso;
    snprintf(label, capacity, "%s", DEBIAN_PARTITION_LABEL);
}

static void build_debian_final_tips(const InstallerState *state, char *first_tip, char *second_tip, size_t capacity)
{
    snprintf(first_tip, capacity, "Only the next restart opens %s. Pick Live.", state->os_name);
    if (state->data_drive)
        snprintf(second_tip, capacity, "Install from its desktop; keep both DEBIAN drives.");
    else
        snprintf(second_tip, capacity, "Install from its desktop; keep %s.", state->setup_label);
}

const OperatingSystemInstaller DEBIAN_INSTALLER = {
    .family_key            = "debian",
    .file_system           = "FAT32",
    .large_file_system     = "NTFS",
    .large_file_label      = DEBIAN_DATA_LABEL,
    .partition_labels      = DEBIAN_PARTITION_LABELS,
    .recognizes_iso        = recognizes_debian_iso,
    .read_iso_details      = read_debian_iso_details,
    .has_all_setup_files   = has_all_debian_setup_files,
    .build_partition_label = build_debian_partition_label,
    .configure_boot        = configure_firmware_boot,
    .remove_boot_entries   = remove_firmware_boot_entries,
    .build_final_tips      = build_debian_final_tips,
};
