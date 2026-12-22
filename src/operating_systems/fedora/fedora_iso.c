#include "common.h"
#include "operating_systems/fedora/fedora_boot_entries.h"
#include "operating_systems/fedora/fedora_iso.h"
#include "operating_systems/fedora/fedora_setup_files.h"
#include "operating_systems/linux_shared/linux_live_media.h"
#include "utilities/file_utilities.h"
#include "utilities/text_utilities.h"

#define MEDIA_LABEL_CAPACITY 64

int recognizes_fedora_iso(char drive_letter)
{
    char media_label[MEDIA_LABEL_CAPACITY];
    if (read_fedora_media_label(drive_letter, media_label, sizeof media_label))
        return contains_case_insensitive(media_label, "Fedora");
    return drive_has_folder(drive_letter, "EFI\\fedora");
}

static int check_fedora_files(const IsoImage *iso, char *reason)
{
    char missing_file[MAX_PATH];
    if (!drive_has_folder(iso->mount_letter, "LiveOS")) {
        snprintf(reason, MESSAGE_CAPACITY, "Use a Fedora Live ISO, like Workstation or KDE.");
        return 0;
    }
    if (!has_all_fedora_setup_files(iso->mount_letter, missing_file, sizeof missing_file)) {
        describe_missing_live_file("Fedora", missing_file, reason);
        return 0;
    }
    if (!fits_on_fat32(iso->mount_letter)) {
        snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: a file is over 4 GB, too big for FAT32.");
        return 0;
    }
    return 1;
}

static void build_fedora_os_name(const char *media_label, char *os_name, size_t capacity)
{
    int release = 0;
    const char *number = strpbrk(media_label, "0123456789");
    if (number && sscanf(number, "%d", &release) == 1) snprintf(os_name, capacity, "Fedora %d", release);
    else snprintf(os_name, capacity, "Fedora");
}

int read_fedora_iso_details(IsoImage *iso, char *reason)
{
    char media_label[MEDIA_LABEL_CAPACITY] = "";
    if (!check_fedora_files(iso, reason) || !check_signed_linux_firmware("Fedora", reason)) return 0;
    if (!read_fedora_media_label(iso->mount_letter, media_label, sizeof media_label)) {
        snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: Fedora's boot menu was not understood.");
        return 0;
    }
    build_fedora_os_name(media_label, iso->os_name, sizeof iso->os_name);
    snprintf(iso->details, sizeof iso->details, "%s", media_label);
    return 1;
}
