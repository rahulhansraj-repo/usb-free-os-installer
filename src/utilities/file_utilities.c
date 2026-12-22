#include "common.h"
#include "utilities/file_utilities.h"

int file_exists(const char *path)
{
    DWORD attributes = GetFileAttributesA(path);
    return attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY);
}

int folder_exists(const char *path)
{
    DWORD attributes = GetFileAttributesA(path);
    return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY);
}

int drive_has_file(char drive_letter, const char *relative_path)
{
    char path[MAX_PATH];
    snprintf(path, sizeof path, "%c:\\%s", drive_letter, relative_path);
    return file_exists(path);
}

int drive_has_folder(char drive_letter, const char *relative_path)
{
    char path[MAX_PATH];
    snprintf(path, sizeof path, "%c:\\%s", drive_letter, relative_path);
    return folder_exists(path);
}

int drive_has_all_files(char drive_letter, const char *const *relative_paths, size_t count,
                        char *missing_file, size_t capacity)
{
    for (size_t index = 0; index < count; index++) {
        if (drive_has_file(drive_letter, relative_paths[index])) continue;
        snprintf(missing_file, capacity, "%s", relative_paths[index]);
        return 0;
    }
    return 1;
}

int read_text_file(const char *path, char *text, size_t capacity)
{
    FILE *file = fopen(path, "rb");
    if (!file) return 0;
    size_t length = fread(text, 1, capacity - 1, file);
    int complete = feof(file) || fgetc(file) == EOF;
    fclose(file);
    text[length] = 0;
    return complete;
}

int write_text_file(const char *path, const char *text)
{
    FILE *file = fopen(path, "wb");
    if (!file) return 0;
    size_t length = strlen(text);
    int written = fwrite(text, 1, length, file) == length;
    return fclose(file) == 0 && written;
}
