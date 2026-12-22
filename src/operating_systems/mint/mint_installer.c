#include "common.h"
#include "installer/steps/firmware_boot_steps.h"
#include "installer/installer_state.h"
#include "installer/iso_image.h"
#include "operating_systems/mint/mint_installer.h"
#include "operating_systems/mint/mint_iso.h"
#include "operating_systems/mint/mint_setup_files.h"

#define MINT_PARTITION_LABEL "MINT_LIVE"

static const char *const MINT_PARTITION_LABELS[] = { MINT_PARTITION_LABEL, NULL };

static void build_mint_partition_label(const IsoImage *iso, char *label, size_t capacity)
{
    (void)iso;
    snprintf(label, capacity, "%s", MINT_PARTITION_LABEL);
}

static void build_mint_final_tips(const InstallerState *state, char *first_tip, char *second_tip, size_t capacity)
{
    snprintf(first_tip, capacity, "Only the next restart opens %s.", state->os_name);
    snprintf(second_tip, capacity, "Use Install on its desktop; keep %s.", state->setup_label);
}

const OperatingSystemInstaller MINT_INSTALLER = {
    .family_key            = "mint",
    .file_system           = "FAT32",
    .partition_labels      = MINT_PARTITION_LABELS,
    .recognizes_iso        = recognizes_mint_iso,
    .read_iso_details      = read_mint_iso_details,
    .has_all_setup_files   = has_all_mint_setup_files,
    .build_partition_label = build_mint_partition_label,
    .configure_boot        = configure_firmware_boot,
    .remove_boot_entries   = remove_firmware_boot_entries,
    .build_final_tips      = build_mint_final_tips,
};
