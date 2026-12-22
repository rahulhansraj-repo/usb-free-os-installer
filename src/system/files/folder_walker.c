#include "common.h"
#include "system/files/folder_walker.h"

int is_navigation_entry(const WIN32_FIND_DATAA *entry)
{
    return strcmp(entry->cFileName, ".") == 0 || strcmp(entry->cFileName, "..") == 0
        || (entry->dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0;
}

int is_folder_entry(const WIN32_FIND_DATAA *entry)
{
    return (entry->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

unsigned long long get_entry_size(const WIN32_FIND_DATAA *entry)
{
    return ((unsigned long long)entry->nFileSizeHigh << 32) | entry->nFileSizeLow;
}

int join_path(const char *folder, const char *name, char *path, size_t capacity)
{
    int length = snprintf(path, capacity, "%s\\%s", folder, name);
    return length > 0 && (size_t)length < capacity;
}

static int visit_folder_entry(const char *folder, const WIN32_FIND_DATAA *entry,
                              FolderFileVisitor visit, void *context)
{
    char path[MAX_PATH];
    if (!join_path(folder, entry->cFileName, path, sizeof path)) return 0;
    if (is_folder_entry(entry)) return visit_folder_files(path, visit, context);
    return visit(path, get_entry_size(entry), context);
}

int visit_folder_files(const char *folder, FolderFileVisitor visit, void *context)
{
    char pattern[MAX_PATH];
    WIN32_FIND_DATAA entry;
    int keep_going = 1;

    if (!join_path(folder, "*", pattern, sizeof pattern)) return 0;
    HANDLE search = FindFirstFileA(pattern, &entry);
    if (search == INVALID_HANDLE_VALUE) return 0;
    do {
        if (!is_navigation_entry(&entry)) keep_going = visit_folder_entry(folder, &entry, visit, context);
    } while (keep_going && FindNextFileA(search, &entry));
    FindClose(search);
    return keep_going;
}
