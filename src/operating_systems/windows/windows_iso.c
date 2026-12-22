#include "common.h"
#include "operating_systems/windows/windows_iso.h"
#include "operating_systems/windows/windows_setup_files.h"
#include "system/system_information.h"
#include "utilities/command_runner.h"
#include "utilities/file_utilities.h"
#include "utilities/text_utilities.h"

#define FIRST_WINDOWS_11_BUILD 22000
#define FIRST_WINDOWS_10_BUILD 10240

static char command_output[COMMAND_OUTPUT_CAPACITY];

int recognizes_windows_iso(char drive_letter)
{
    return drive_has_file(drive_letter, "setup.exe") && drive_has_file(drive_letter, "sources\\boot.wim");
}

static void describe_missing_windows_file(const char *missing_file, char *reason)
{
    const char *description = "Wrong ISO: Windows setup files are missing.";
    if (strcmp(missing_file, get_required_boot_file()) == 0)
        description = is_uefi_firmware() ? "Wrong ISO: it does not match this PC's CPU."
                                         : "Wrong ISO: it cannot boot on a BIOS PC.";
    else if (strstr(missing_file, "install"))
        description = "Wrong ISO: no install.wim or install.esd.";
    snprintf(reason, MESSAGE_CAPACITY, "%s", description);
}

static int read_image_information(const char *image_path)
{
    char command[MAX_PATH + 64];
    snprintf(command, sizeof command, "dism /English /Get-WimInfo /WimFile:%s /Index:1", image_path);
    return run_command(command, command_output, sizeof command_output) == 0;
}

static void parse_edition_name(const char *output, char *edition, size_t capacity)
{
    const char *name = strstr(output, "Name : ");
    size_t length = 0;
    if (name) {
        for (name += 7; *name && *name != '\r' && *name != '\n' && length + 1 < capacity; name++)
            edition[length++] = *name;
    }
    edition[length] = 0;
}

static int parse_build_number(const char *output)
{
    const char *version = strstr(output, "Version : ");
    int major, minor, build;
    if (version && sscanf(version + 10, "%d.%d.%d", &major, &minor, &build) == 3) return build;
    return 0;
}

static int classify_windows_version(const char *edition, int build_number)
{
    if (contains_case_insensitive(edition, "Windows 11")) return 11;
    if (contains_case_insensitive(edition, "Windows 10")) return 10;
    if (build_number >= FIRST_WINDOWS_11_BUILD) return 11;
    if (build_number >= FIRST_WINDOWS_10_BUILD) return 10;
    return 0;
}

static void describe_windows_iso(IsoImage *iso, const char *edition, int build_number, int major_version)
{
    snprintf(iso->os_name, sizeof iso->os_name, "Windows %d", major_version);
    snprintf(iso->details, sizeof iso->details, "%.90s · build %d", edition[0] ? edition : iso->os_name, build_number);
    if (major_version == 11 && !is_uefi_firmware())
        snprintf(iso->warning, sizeof iso->warning, "This PC uses BIOS mode. Windows 11 Setup may refuse it.");
}

static int read_windows_version(IsoImage *iso, char *reason)
{
    char image_path[MAX_PATH], edition[128];
    find_windows_install_image(iso->mount_letter, image_path, sizeof image_path);
    if (!read_image_information(image_path)) {
        snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: the Windows image could not be read.");
        return 0;
    }
    parse_edition_name(command_output, edition, sizeof edition);
    int build_number = parse_build_number(command_output);
    if (contains_case_insensitive(edition, "Server")) {
        snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: Windows Server is not supported.");
        return 0;
    }
    int major_version = classify_windows_version(edition, build_number);
    if (!major_version) {
        snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: no Windows 10 or 11 found inside.");
        return 0;
    }
    describe_windows_iso(iso, edition, build_number, major_version);
    return 1;
}

int read_windows_iso_details(IsoImage *iso, char *reason)
{
    char missing_file[MAX_PATH];
    if (!has_all_windows_setup_files(iso->mount_letter, missing_file, sizeof missing_file)) {
        describe_missing_windows_file(missing_file, reason);
        return 0;
    }
    return read_windows_version(iso, reason);
}
