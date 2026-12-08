#include "common.h"
#include "arch/arch_boot_entries.h"
#include "utilities/file_utilities.h"

#define BOOT_FILE_CAPACITY (64 * 1024)

/* Kernel parameters that tell archiso where its live media is. */
static const char *MEDIA_PARAMETERS[] = { "archisosearchuuid=", "archisolabel=", "archisodevice=" };

/* Where archiso keeps its boot menus (systemd-boot and GRUB). */
static const char *BOOT_CONFIGURATION_FOLDERS[] = { "loader\\entries", "boot\\grub", "EFI\\BOOT" };
static const char *BOOT_CONFIGURATION_PATTERNS[] = { "*.conf", "*.cfg" };

#define COUNT_OF(array) (sizeof (array) / sizeof (array)[0])

static char original_text[BOOT_FILE_CAPACITY];
static char adapted_text[BOOT_FILE_CAPACITY];

static int is_parameter_boundary(char character)
{
    return character == ' ' || character == '\t' || character == '\n' || character == '\r'
        || character == '"' || character == '\'' || character == 0;
}

/* Length of the media parameter name starting at "text", or 0. */
static size_t match_media_parameter(const char *text, const char *line_start)
{
    if (text > line_start && !is_parameter_boundary(text[-1])) return 0;
    for (size_t index = 0; index < COUNT_OF(MEDIA_PARAMETERS); index++) {
        size_t length = strlen(MEDIA_PARAMETERS[index]);
        if (strncmp(text, MEDIA_PARAMETERS[index], length) == 0) return length;
    }
    return 0;
}

static const char *skip_parameter_value(const char *text)
{
    while (!is_parameter_boundary(*text)) text++;
    return text;
}

/* Returns the number of replacements, or -1 if the result does not fit. */
static int replace_media_parameters(const char *text, const char *label, char *output, size_t capacity)
{
    char replacement[64];
    size_t replacement_length = (size_t)snprintf(replacement, sizeof replacement, "archisolabel=%s", label);
    size_t length = 0;
    int replacements = 0;

    for (const char *cursor = text; *cursor; ) {
        size_t name_length = match_media_parameter(cursor, text);
        if (name_length) {
            if (length + replacement_length >= capacity) return -1;
            memcpy(output + length, replacement, replacement_length);
            length += replacement_length;
            cursor = skip_parameter_value(cursor + name_length);
            replacements++;
            continue;
        }
        if (length + 1 >= capacity) return -1;
        output[length++] = *cursor++;
    }
    output[length] = 0;
    return replacements;
}

static int adapt_boot_configuration_file(const char *path, const char *label, int *total_replacements, char *error)
{
    if (!read_text_file(path, original_text, sizeof original_text)) {
        snprintf(error, MESSAGE_CAPACITY, "Could not read %s", path);
        return 0;
    }
    int replacements = replace_media_parameters(original_text, label, adapted_text, sizeof adapted_text);
    if (replacements < 0) {
        snprintf(error, MESSAGE_CAPACITY, "Boot file is too large: %s", path);
        return 0;
    }
    if (replacements == 0) return 1;
    if (!write_text_file(path, adapted_text)) {
        snprintf(error, MESSAGE_CAPACITY, "Could not write %s", path);
        return 0;
    }
    *total_replacements += replacements;
    return 1;
}

static int adapt_boot_configuration_folder(char setup_drive, const char *folder, const char *pattern,
                                           const char *label, int *total_replacements, char *error)
{
    char search_pattern[MAX_PATH], path[MAX_PATH];
    WIN32_FIND_DATAA entry;
    int succeeded = 1;

    snprintf(search_pattern, sizeof search_pattern, "%c:\\%s\\%s", setup_drive, folder, pattern);
    HANDLE search = FindFirstFileA(search_pattern, &entry);
    if (search == INVALID_HANDLE_VALUE) return 1;   /* this boot loader is not used */
    do {
        if (entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        int length = snprintf(path, sizeof path, "%c:\\%s\\%s", setup_drive, folder, entry.cFileName);
        if (length < 0 || (size_t)length >= sizeof path) {
            snprintf(error, MESSAGE_CAPACITY, "Path too long: %s", entry.cFileName);
            succeeded = 0;
            break;
        }
        succeeded = adapt_boot_configuration_file(path, label, total_replacements, error);
    } while (succeeded && FindNextFileA(search, &entry));
    FindClose(search);
    return succeeded;
}

int adapt_arch_boot_entries(char setup_drive, const char *setup_label, char *error)
{
    int total_replacements = 0;
    for (size_t folder = 0; folder < COUNT_OF(BOOT_CONFIGURATION_FOLDERS); folder++)
        for (size_t pattern = 0; pattern < COUNT_OF(BOOT_CONFIGURATION_PATTERNS); pattern++)
            if (!adapt_boot_configuration_folder(setup_drive, BOOT_CONFIGURATION_FOLDERS[folder],
                                                 BOOT_CONFIGURATION_PATTERNS[pattern], setup_label,
                                                 &total_replacements, error))
                return 0;
    if (total_replacements > 0) return 1;
    snprintf(error, MESSAGE_CAPACITY, "No Arch boot entries were found to adapt.");
    return 0;
}
