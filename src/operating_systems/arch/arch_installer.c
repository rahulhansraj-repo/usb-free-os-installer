#include "common.h"
#include "operating_systems/arch/arch_boot_entries.h"
#include "operating_systems/arch/arch_installer.h"
#include "operating_systems/arch/arch_iso.h"
#include "operating_systems/arch/arch_setup_files.h"
#include "installer/steps/firmware_boot_steps.h"
#include "installer/installer_state.h"
#include "installer/iso_image.h"

static const char *const ARCH_PARTITION_LABELS[] = { "ARCH_LIVE", NULL };

static void build_arch_partition_label(const IsoImage *iso, char *label, size_t capacity)
{
    (void)iso;
    snprintf(label, capacity, "ARCH_LIVE");
}

static void build_arch_final_tips(const InstallerState *state, char *first_tip, char *second_tip, size_t capacity)
{
    snprintf(first_tip, capacity, "Only the next restart opens %s.", state->os_name);
    snprintf(second_tip, capacity, "Run archinstall there; keep the %s drive.", state->setup_label);
}

const OperatingSystemInstaller ARCH_INSTALLER = {
    .family_key            = "arch",
    .file_system           = "FAT32",
    .partition_labels      = ARCH_PARTITION_LABELS,
    .recognizes_iso        = recognizes_arch_iso,
    .read_iso_details      = read_arch_iso_details,
    .has_all_setup_files   = has_all_arch_setup_files,
    .build_partition_label = build_arch_partition_label,
    .adapt_copied_files    = adapt_arch_boot_entries,
    .configure_boot        = configure_firmware_boot,
    .remove_boot_entries   = remove_firmware_boot_entries,
    .build_final_tips      = build_arch_final_tips,
};
