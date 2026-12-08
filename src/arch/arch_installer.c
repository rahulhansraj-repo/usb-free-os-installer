#include "common.h"
#include "arch/arch_boot_entries.h"
#include "arch/arch_installer.h"
#include "arch/arch_iso.h"
#include "arch/arch_setup_files.h"
#include "installer/firmware_boot_steps.h"
#include "installer/installer_state.h"
#include "installer/iso_image.h"

/* FAT32 labels are at most 11 characters; the boot entries search for this label. */
static void build_arch_partition_label(const IsoImage *iso, char *label, size_t capacity)
{
    (void)iso;
    snprintf(label, capacity, "ARCH_LIVE");
}

/* Arch is installed from the live system with the archinstall script. */
static void build_arch_final_tips(const InstallerState *state, char *first_tip, char *second_tip, size_t capacity)
{
    snprintf(first_tip, capacity, "Only the next restart opens %s.", state->os_name);
    snprintf(second_tip, capacity, "Run archinstall there; keep the %s drive.", state->setup_label);
}

/* Arch boots like Ubuntu and Kali, after its boot entries are adapted. */
const OperatingSystemInstaller ARCH_INSTALLER = {
    .family_key            = "arch",
    .file_system           = "FAT32",
    .recognizes_iso        = recognizes_arch_iso,
    .read_iso_details      = read_arch_iso_details,
    .has_all_setup_files   = has_all_arch_setup_files,
    .build_partition_label = build_arch_partition_label,
    .adapt_copied_files    = adapt_arch_boot_entries,
    .configure_boot        = configure_firmware_boot,
    .remove_boot_entries   = remove_firmware_boot_entries,
    .build_final_tips      = build_arch_final_tips,
};
