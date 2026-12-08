#include "common.h"
#include "installer/firmware_boot_steps.h"
#include "installer/installer_state.h"
#include "installer/iso_image.h"
#include "kali/kali_installer.h"
#include "kali/kali_iso.h"
#include "kali/kali_setup_files.h"

/* FAT32 labels are at most 11 characters. */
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

/* Kali boots like Ubuntu: a firmware entry armed with BootNext. Its live
 * system file can be over 4 GB, so that file may go to an NTFS partition. */
const OperatingSystemInstaller KALI_INSTALLER = {
    .family_key            = "kali",
    .file_system           = "FAT32",
    .large_file_system     = "NTFS",
    .large_file_label      = "KALI_DATA",
    .recognizes_iso        = recognizes_kali_iso,
    .read_iso_details      = read_kali_iso_details,
    .has_all_setup_files   = has_all_kali_setup_files,
    .build_partition_label = build_kali_partition_label,
    .configure_boot        = configure_firmware_boot,
    .remove_boot_entries   = remove_firmware_boot_entries,
    .build_final_tips      = build_kali_final_tips,
};
