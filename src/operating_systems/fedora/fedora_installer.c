#include "common.h"
#include "operating_systems/fedora/fedora_boot_entries.h"
#include "operating_systems/fedora/fedora_installer.h"
#include "operating_systems/fedora/fedora_iso.h"
#include "operating_systems/fedora/fedora_setup_files.h"
#include "installer/steps/firmware_boot_steps.h"
#include "installer/installer_state.h"
#include "installer/iso_image.h"

#define FEDORA_PARTITION_LABEL "FEDORA_LIVE"

static const char *const FEDORA_PARTITION_LABELS[] = { FEDORA_PARTITION_LABEL, NULL };

static void build_fedora_partition_label(const IsoImage *iso, char *label, size_t capacity)
{
    (void)iso;
    snprintf(label, capacity, "%s", FEDORA_PARTITION_LABEL);
}

static void build_fedora_final_tips(const InstallerState *state, char *first_tip, char *second_tip, size_t capacity)
{
    snprintf(first_tip, capacity, "Only the next restart opens %s.", state->os_name);
    snprintf(second_tip, capacity, "Use Install on its desktop; keep %s.", state->setup_label);
}

const OperatingSystemInstaller FEDORA_INSTALLER = {
    .family_key            = "fedora",
    .file_system           = "FAT32",
    .partition_labels      = FEDORA_PARTITION_LABELS,
    .recognizes_iso        = recognizes_fedora_iso,
    .read_iso_details      = read_fedora_iso_details,
    .has_all_setup_files   = has_all_fedora_setup_files,
    .build_partition_label = build_fedora_partition_label,
    .adapt_copied_files    = adapt_fedora_boot_entries,
    .configure_boot        = configure_firmware_boot,
    .remove_boot_entries   = remove_firmware_boot_entries,
    .build_final_tips      = build_fedora_final_tips,
};
