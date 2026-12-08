#include "common.h"
#include "installer/iso_image.h"
#include "utilities/command_runner.h"
#include "utilities/text_utilities.h"

/* The smallest supported ISO (Arch Linux) is a little over 1 GB. */
#define MINIMUM_ISO_BYTES (512 * BYTES_PER_MEBIBYTE)

static char command_output[COMMAND_OUTPUT_CAPACITY];

static int has_iso_extension(const char *path)
{
    const char *extension = strrchr(path, '.');
    return extension && _stricmp(extension, ".iso") == 0;
}

int validate_iso_path(const char *path, IsoImage *iso, char *reason)
{
    WIN32_FILE_ATTRIBUTE_DATA attributes = { 0 };
    const char *problem = NULL;

    if (!*path) problem = "Wrong path: nothing was entered.";
    else if (!GetFileAttributesExA(path, GetFileExInfoStandard, &attributes)) problem = "Wrong path: no file exists there.";
    else if (attributes.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) problem = "Wrong path: that is a folder, not a file.";
    else if (!has_iso_extension(path)) problem = "Wrong path: the file is not an .iso file.";
    else if (!GetFullPathNameA(path, MAX_PATH, iso->path, NULL)) problem = "Wrong path: it could not be read.";

    if (problem) {
        snprintf(reason, MESSAGE_CAPACITY, "%s", problem);
        return 0;
    }
    iso->size_bytes = ((unsigned long long)attributes.nFileSizeHigh << 32) | attributes.nFileSizeLow;
    if (iso->size_bytes >= MINIMUM_ISO_BYTES) return 1;
    snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: too small to be a setup ISO.");
    return 0;
}

static void build_mount_script(const char *iso_path, char *script, size_t capacity)
{
    char escaped_path[MAX_PATH * 2];
    escape_powershell_string(iso_path, escaped_path, sizeof escaped_path);
    snprintf(script, capacity,
        "try {\r\n"
        "  $iso = '%s'\r\n"
        "  $img = Get-DiskImage -ImagePath $iso\r\n"
        "  $m = 0\r\n"
        "  if (-not $img.Attached) { $img = Mount-DiskImage -ImagePath $iso -StorageType ISO -PassThru; $m = 1 }\r\n"
        "  $l = $null\r\n"
        "  for ($i = 0; $i -lt 40 -and -not $l; $i++) {\r\n"
        "    $l = ($img | Get-Volume).DriveLetter\r\n"
        "    if (-not $l) { Start-Sleep -Milliseconds 250 }\r\n"
        "  }\r\n"
        "  'MOUNTED=' + $m\r\n"
        "  'LETTER=' + $l\r\n"
        "} catch { 'ERR=' + $_.Exception.Message }\r\n", escaped_path);
}

static int parse_mount_result(const char *output, IsoImage *iso, char *reason)
{
    char value[MESSAGE_CAPACITY];
    if (find_key_value(output, "ERR", value, sizeof value)) {
        snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: Windows could not open this file.");
        return 0;
    }
    if (find_key_value(output, "MOUNTED", value, sizeof value)) iso->mounted_by_installer = atoi(value);
    if (!find_key_value(output, "LETTER", value, sizeof value) || !isalpha((unsigned char)value[0])) {
        snprintf(reason, MESSAGE_CAPACITY, "Wrong ISO: it opened but got no drive letter.");
        return 0;
    }
    iso->mount_letter = (char)toupper((unsigned char)value[0]);
    return 1;
}

int mount_iso_image(IsoImage *iso, char *reason)
{
    char script[4096];
    build_mount_script(iso->path, script, sizeof script);
    run_powershell_script(script, command_output, sizeof command_output);
    return parse_mount_result(command_output, iso, reason);
}

void unmount_iso_image(IsoImage *iso)
{
    char escaped_path[MAX_PATH * 2], script[1024];
    if (!iso || !iso->mount_letter) return;
    if (iso->mounted_by_installer) {
        escape_powershell_string(iso->path, escaped_path, sizeof escaped_path);
        snprintf(script, sizeof script, "try { Dismount-DiskImage -ImagePath '%s' | Out-Null } catch { }\r\n",
                 escaped_path);
        run_powershell_script(script, command_output, sizeof command_output);
    }
    iso->mount_letter = 0;
    iso->mounted_by_installer = 0;
}
