#include "common.h"
#include "arch/arch_iso.h"
#include "arch/arch_setup_files.h"
#include "installer/linux_live_media.h"
#include "system/system_information.h"
#include "utilities/file_utilities.h"
#include "utilities/text_utilities.h"

int recognizes_arch_iso(char drive_letter)
{
    return drive_has_folder(drive_letter, "arch\\boot") && drive_has_folder(drive_letter, "arch\\x86_64");
}

static void describe_missing_arch_file(const char *missing_file, char *reason)
{
    const char *description = "Wrong ISO: Arch boot files are missing.";
    if (strcmp(missing_file, get_required_boot_file()) == 0)
        description = "Wrong ISO: it does not match this PC's CPU.";
    snprintf(reason, MESSAGE_CAPACITY, "%s", description);
}

static int check_arch_files(const IsoImage *iso, char *reason)
{
    char missing_file[MAX_PATH];
    if (!has_all_arch_setup_files(iso->mount_letter, missing_file, sizeof missing_file)) {
        describe_missing_arch_file(missing_file, reason);
        return 0;
    }
    if (!fits_on_fat32(iso->mount_letter)) {
        snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: a file is over 4 GB, too big for FAT32.");
        return 0;
    }
    return 1;
}

/* arch\version holds the release date, e.g. "2026.12.01". */
static void read_arch_release(char drive_letter, char *release, size_t capacity)
{
    char path[MAX_PATH], text[64];
    snprintf(path, sizeof path, "%c:\\arch\\version", drive_letter);
    release[0] = 0;
    if (!read_text_file(path, text, sizeof text)) return;
    text[strcspn(text, "\r\n")] = 0;
    trim_whitespace(text);
    snprintf(release, capacity, "%.*s", (int)capacity - 1, text);
}

static void describe_arch_iso(IsoImage *iso, const char *release)
{
    if (release[0]) {
        snprintf(iso->os_name, sizeof iso->os_name, "Arch Linux %s", release);
        snprintf(iso->details, sizeof iso->details, "Arch Linux %s · x86_64 live ISO", release);
        return;
    }
    snprintf(iso->os_name, sizeof iso->os_name, "Arch Linux");
    snprintf(iso->details, sizeof iso->details, "Arch Linux · x86_64 live ISO");
}

int read_arch_iso_details(IsoImage *iso, char *reason)
{
    char release[16];
    /* Arch's boot loader is not signed, so it cannot start while Secure Boot is on. */
    if (!check_arch_files(iso, reason) || !check_unsigned_linux_firmware("Arch Linux", reason)) return 0;
    read_arch_release(iso->mount_letter, release, sizeof release);
    describe_arch_iso(iso, release);
    return 1;
}
