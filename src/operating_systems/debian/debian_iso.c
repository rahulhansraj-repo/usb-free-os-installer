#include "common.h"
#include "operating_systems/debian/debian_iso.h"
#include "operating_systems/debian/debian_setup_files.h"
#include "operating_systems/linux_shared/linux_live_media.h"
#include "utilities/file_utilities.h"
#include "utilities/text_utilities.h"

#define DISK_INFORMATION_CAPACITY 256
#define DEBIAN_LIVE_FILESYSTEM    "live\\filesystem.squashfs"

int recognizes_debian_iso(char drive_letter)
{
    char disk_information[DISK_INFORMATION_CAPACITY];
    return read_disk_information(drive_letter, disk_information, sizeof disk_information)
        && contains_case_insensitive(disk_information, "Debian GNU/Linux");
}

static int check_debian_files(const IsoImage *iso, char *reason)
{
    char missing_file[MAX_PATH];
    if (!drive_has_file(iso->mount_letter, DEBIAN_LIVE_FILESYSTEM)) {
        snprintf(reason, MESSAGE_CAPACITY, "Use a Debian Live ISO. The Installer ISO needs a USB.");
        return 0;
    }
    if (!has_all_debian_setup_files(iso->mount_letter, missing_file, sizeof missing_file)) {
        describe_missing_live_file("Debian", missing_file, reason);
        return 0;
    }
    return 1;
}

static void build_debian_os_name(const char *disk_information, char *os_name, size_t capacity)
{
    int major = 0, minor = 0;
    const char *version = strpbrk(disk_information, "0123456789");
    if (version && sscanf(version, "%d.%d", &major, &minor) == 2)
        snprintf(os_name, capacity, "Debian %d.%d", major, minor);
    else
        snprintf(os_name, capacity, "Debian Live");
}

static void build_debian_details(const char *disk_information, char *details, size_t capacity)
{
    const char *name = strstr(disk_information, "Debian");
    snprintf(details, capacity, "%s", name ? name : disk_information);
    char *last_word = strrchr(details, ' ');
    if (last_word && strchr(last_word, 'T') && strchr(last_word, ':')) *last_word = 0;
}

int read_debian_iso_details(IsoImage *iso, char *reason)
{
    char disk_information[DISK_INFORMATION_CAPACITY] = "";
    if (!check_debian_files(iso, reason) || !check_signed_linux_firmware("Debian", reason)) return 0;
    read_disk_information(iso->mount_letter, disk_information, sizeof disk_information);
    build_debian_os_name(disk_information, iso->os_name, sizeof iso->os_name);
    build_debian_details(disk_information, iso->details, sizeof iso->details);
    return 1;
}
