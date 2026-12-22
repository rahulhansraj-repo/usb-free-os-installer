#include "common.h"
#include "operating_systems/arch/arch_boot_entries.h"
#include "operating_systems/linux_shared/boot_file_adapter.h"

static const char *MEDIA_PARAMETERS[] = { "archisosearchuuid=", "archisolabel=", "archisodevice=" };

static const char *const BOOT_CONFIGURATION_FOLDERS[] = { "loader\\entries", "boot\\grub", "EFI\\BOOT" };

#define COUNT_OF(array) (sizeof (array) / sizeof (array)[0])

static int is_parameter_boundary(char character)
{
    return character == ' ' || character == '\t' || character == '\n' || character == '\r'
        || character == '"' || character == '\'' || character == 0;
}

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

int adapt_arch_boot_entries(char setup_drive, const char *setup_label, char *error)
{
    return adapt_boot_files(setup_drive, setup_label, BOOT_CONFIGURATION_FOLDERS,
                            COUNT_OF(BOOT_CONFIGURATION_FOLDERS), replace_media_parameters, error);
}
