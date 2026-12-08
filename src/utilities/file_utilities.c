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

/* Binary mode keeps the file's own line endings. */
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
