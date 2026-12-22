#include "common.h"
#include "operating_systems/linux_shared/boot_file_adapter.h"
#include "utilities/file_utilities.h"

static const char *BOOT_CONFIGURATION_PATTERNS[] = { "*.conf", "*.cfg" };

#define PATTERN_COUNT (sizeof BOOT_CONFIGURATION_PATTERNS / sizeof BOOT_CONFIGURATION_PATTERNS[0])

static char original_text[BOOT_FILE_CAPACITY];
static char adapted_text[BOOT_FILE_CAPACITY];

static int adapt_boot_configuration_file(const char *path, const char *label, BootFileRewriter rewrite,
                                         int *total_replacements, char *error)
{
    if (!read_text_file(path, original_text, sizeof original_text)) {
        snprintf(error, MESSAGE_CAPACITY, "Could not read %s", path);
        return 0;
    }
    int replacements = rewrite(original_text, label, adapted_text, sizeof adapted_text);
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
                                           const char *label, BootFileRewriter rewrite,
                                           int *total_replacements, char *error)
{
    char search_pattern[MAX_PATH], path[MAX_PATH];
    WIN32_FIND_DATAA entry;
    int succeeded = 1;

    snprintf(search_pattern, sizeof search_pattern, "%c:\\%s\\%s", setup_drive, folder, pattern);
    HANDLE search = FindFirstFileA(search_pattern, &entry);
    if (search == INVALID_HANDLE_VALUE) return 1;
    do {
        if (entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        int length = snprintf(path, sizeof path, "%c:\\%s\\%s", setup_drive, folder, entry.cFileName);
        if (length < 0 || (size_t)length >= sizeof path) {
            snprintf(error, MESSAGE_CAPACITY, "Path too long: %s", entry.cFileName);
            succeeded = 0;
            break;
        }
        succeeded = adapt_boot_configuration_file(path, label, rewrite, total_replacements, error);
    } while (succeeded && FindNextFileA(search, &entry));
    FindClose(search);
    return succeeded;
}

int adapt_boot_files(char setup_drive, const char *setup_label, const char *const *folders, size_t folder_count,
                     BootFileRewriter rewrite, char *error)
{
    int total_replacements = 0;
    for (size_t folder = 0; folder < folder_count; folder++)
        for (size_t pattern = 0; pattern < PATTERN_COUNT; pattern++)
            if (!adapt_boot_configuration_folder(setup_drive, folders[folder], BOOT_CONFIGURATION_PATTERNS[pattern],
                                                 setup_label, rewrite, &total_replacements, error))
                return 0;
    if (total_replacements > 0) return 1;
    snprintf(error, MESSAGE_CAPACITY, "No boot entries were found to adapt.");
    return 0;
}
