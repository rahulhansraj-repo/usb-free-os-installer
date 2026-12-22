#ifndef OPERATING_SYSTEM_INSTALLER_H
#define OPERATING_SYSTEM_INSTALLER_H

#include <stddef.h>

struct IsoImage;
struct InstallerState;

typedef struct OperatingSystemInstaller {
    const char *family_key;

    const char *file_system;

    const char *large_file_system;
    const char *large_file_label;

    const char *const *partition_labels;

    int  (*recognizes_iso)(char drive_letter);

    int  (*read_iso_details)(struct IsoImage *iso, char *reason);

    int  (*has_all_setup_files)(char drive_letter, char *missing_file, size_t capacity);

    void (*build_partition_label)(const struct IsoImage *iso, char *label, size_t capacity);

    int  (*adapt_copied_files)(char setup_drive, const char *setup_label, char *error);

    int  (*configure_boot)(struct InstallerState *state);

    void (*remove_boot_entries)(struct InstallerState *state);

    void (*build_final_tips)(const struct InstallerState *state,
                             char *first_tip, char *second_tip, size_t capacity);
} OperatingSystemInstaller;

const OperatingSystemInstaller *find_installer_for_iso(char drive_letter);
const OperatingSystemInstaller *find_installer_by_family(const char *family_key);
int is_installer_partition_label(const char *label);

#endif
