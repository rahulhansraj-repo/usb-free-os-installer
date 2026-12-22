#include "common.h"
#include "operating_systems/fedora/fedora_boot_entries.h"
#include "operating_systems/linux_shared/boot_file_adapter.h"
#include "utilities/file_utilities.h"

#define MEDIA_LABEL_PARAMETER "CDLABEL="
#define MEDIA_LABEL_CAPACITY  64

static const char *const BOOT_MENU_FOLDERS[] = { "boot\\grub2", "EFI\\BOOT" };
static const char *const BOOT_MENU_FILES[] = { "boot\\grub2\\grub.cfg", "EFI\\BOOT\\grub.cfg" };

#define COUNT_OF(array) (sizeof (array) / sizeof (array)[0])

static char menu_text[BOOT_FILE_CAPACITY];

static int find_media_label(const char *text, char *label, size_t capacity)
{
    const char *parameter = strstr(text, MEDIA_LABEL_PARAMETER);
    if (!parameter) return 0;
    const char *value = parameter + strlen(MEDIA_LABEL_PARAMETER);
    size_t length = strcspn(value, " \t\r\n\"'");
    if (length == 0 || length >= capacity) return 0;
    memcpy(label, value, length);
    label[length] = 0;
    return 1;
}

int read_fedora_media_label(char drive_letter, char *label, size_t capacity)
{
    char path[MAX_PATH];
    for (size_t index = 0; index < COUNT_OF(BOOT_MENU_FILES); index++) {
        snprintf(path, sizeof path, "%c:\\%s", drive_letter, BOOT_MENU_FILES[index]);
        if (read_text_file(path, menu_text, sizeof menu_text) && find_media_label(menu_text, label, capacity)) return 1;
    }
    return 0;
}

static int replace_media_label(const char *text, const char *setup_label, char *output, size_t capacity)
{
    char media_label[MEDIA_LABEL_CAPACITY];
    size_t setup_length = strlen(setup_label), length = 0;
    int replacements = 0;

    if (!find_media_label(text, media_label, sizeof media_label)) return 0;
    size_t media_length = strlen(media_label);
    while (*text) {
        int is_match = strncmp(text, media_label, media_length) == 0;
        const char *piece = is_match ? setup_label : text;
        size_t piece_length = is_match ? setup_length : 1;
        if (length + piece_length >= capacity) return -1;
        memcpy(output + length, piece, piece_length);
        length += piece_length;
        text += is_match ? media_length : 1;
        replacements += is_match;
    }
    output[length] = 0;
    return replacements;
}

int adapt_fedora_boot_entries(char setup_drive, const char *setup_label, char *error)
{
    return adapt_boot_files(setup_drive, setup_label, BOOT_MENU_FOLDERS, COUNT_OF(BOOT_MENU_FOLDERS),
                            replace_media_label, error);
}
