/*
 * The interface every supported operating system implements.
 *
 * The shared install flow only talks to this interface, so supporting a
 * new operating system means adding one module (see windows/, ubuntu/, kali/, arch/)
 * and registering it in operating_system_registry.c. The flow itself does
 * not change.
 */
#ifndef OPERATING_SYSTEM_INSTALLER_H
#define OPERATING_SYSTEM_INSTALLER_H

#include <stddef.h>

struct IsoImage;
struct InstallerState;

typedef struct OperatingSystemInstaller {
    /* Saved in the state file so --cleanup knows which module to use. */
    const char *family_key;

    /* File system of the setup partition, "NTFS" or "FAT32". */
    const char *file_system;

    /* Optional (may be NULL): when the ISO has files too big for FAT32,
     * they go to a second partition with this file system and label.
     * Only for systems that search every partition for their files. */
    const char *large_file_system;
    const char *large_file_label;

    /* Quick look at a mounted ISO: is it this operating system? */
    int  (*recognizes_iso)(char drive_letter);

    /* Full check of the ISO; fills os_name, details and warning.
     * "reason" holds MESSAGE_CAPACITY characters. */
    int  (*read_iso_details)(struct IsoImage *iso, char *reason);

    /* Used for the ISO and again after copying. */
    int  (*has_all_setup_files)(char drive_letter, char *missing_file, size_t capacity);

    void (*build_partition_label)(const struct IsoImage *iso, char *label, size_t capacity);

    /* Optional (may be NULL): changes copied files so they boot from the
     * setup partition, e.g. Arch boot entries. "error" holds MESSAGE_CAPACITY. */
    int  (*adapt_copied_files)(char setup_drive, const char *setup_label, char *error);

    /* Adds and arms the one-time boot entry, showing its own task rows. */
    int  (*configure_boot)(struct InstallerState *state);

    /* Silently removes this module's boot entries. */
    void (*remove_boot_entries)(struct InstallerState *state);

    /* Two short lines for the final screen. */
    void (*build_final_tips)(const struct InstallerState *state,
                             char *first_tip, char *second_tip, size_t capacity);
} OperatingSystemInstaller;

const OperatingSystemInstaller *find_installer_for_iso(char drive_letter);
const OperatingSystemInstaller *find_installer_by_family(const char *family_key);

#endif
