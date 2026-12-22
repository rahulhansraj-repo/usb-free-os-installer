#include "common.h"
#include "system/boot/boot_configuration.h"
#include "utilities/command_runner.h"
#include "utilities/text_utilities.h"

static char bcdedit_output[COMMAND_OUTPUT_CAPACITY];

static int run_bcdedit_arguments(const char *arguments, char *error)
{
    char command[1200];
    snprintf(command, sizeof command, "bcdedit %s", arguments);
    if (run_command(command, bcdedit_output, sizeof bcdedit_output) == 0) return 1;
    if (error) copy_first_line(bcdedit_output, error, MESSAGE_CAPACITY);
    return 0;
}

int run_bcdedit(char *error, const char *format, ...)
{
    char arguments[1024];
    va_list list;
    va_start(list, format);
    vsnprintf(arguments, sizeof arguments, format, list);
    va_end(list);
    return run_bcdedit_arguments(arguments, error);
}

int create_bcdedit_entry(char *entry, size_t entry_capacity, char *error, const char *format, ...)
{
    char arguments[1024];
    va_list list;
    va_start(list, format);
    vsnprintf(arguments, sizeof arguments, format, list);
    va_end(list);

    entry[0] = 0;
    if (!run_bcdedit_arguments(arguments, error)) return 0;
    if (extract_entry_identifier(bcdedit_output, entry, entry_capacity)) return 1;
    if (error) snprintf(error, MESSAGE_CAPACITY, "bcdedit did not return an entry identifier.");
    return 0;
}

const char *get_bcdedit_output(void)
{
    return bcdedit_output;
}

void build_boot_backup_path(char system_drive, char *path, size_t capacity)
{
    SYSTEMTIME now;
    GetLocalTime(&now);
    snprintf(path, capacity, "%c:\\BCD-backup-%04d%02d%02d-%02d%02d%02d", system_drive,
             now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute, now.wSecond);
}

int backup_boot_configuration(const char *backup_path, char *error)
{
    return run_bcdedit(error, "/export \"%s\"", backup_path);
}

void delete_boot_entry(const char *entry)
{
    run_bcdedit(NULL, "/delete %s", entry);
}

static size_t get_entry_block_length(const char *block)
{
    const char *end = strstr(block, "\n\n");
    return end ? (size_t)(end - block) : strlen(block);
}

static int block_contains(const char *block, size_t length, const char *search)
{
    size_t search_length = strlen(search);
    for (size_t index = 0; index + search_length <= length; index++)
        if (_strnicmp(block + index, search, search_length) == 0) return 1;
    return 0;
}

static int block_points_at_drive(const char *block, size_t length, char drive_letter)
{
    char partition_device[] = "partition=?:", ramdisk_device[] = "[?:]";
    partition_device[10] = drive_letter;
    ramdisk_device[1] = drive_letter;
    return block_contains(block, length, partition_device) || block_contains(block, length, ramdisk_device);
}

static int read_block_identifier(const char *block, size_t length, char *entry)
{
    const char *name = memchr(block, '{', length);
    char text[BOOT_ENTRY_CAPACITY];
    if (!name) return 0;
    snprintf(text, sizeof text, "%.38s", name);
    return extract_entry_identifier(text, entry, BOOT_ENTRY_CAPACITY);
}

int find_boot_entries_of_drive(const char *listing, char drive_letter,
                               char entries[][BOOT_ENTRY_CAPACITY], int maximum)
{
    int count = 0;
    while (*listing && count < maximum) {
        size_t length = get_entry_block_length(listing);
        if (block_points_at_drive(listing, length, drive_letter) && read_block_identifier(listing, length, entries[count]))
            count++;
        listing += length;
        listing += strspn(listing, "\n");
    }
    return count;
}
