#ifndef FOLDER_WALKER_H
#define FOLDER_WALKER_H

#include "common.h"

typedef int (*FolderFileVisitor)(const char *path, unsigned long long size, void *context);

int visit_folder_files(const char *folder, FolderFileVisitor visit, void *context);

int is_navigation_entry(const WIN32_FIND_DATAA *entry);
int is_folder_entry(const WIN32_FIND_DATAA *entry);
unsigned long long get_entry_size(const WIN32_FIND_DATAA *entry);

int join_path(const char *folder, const char *name, char *path, size_t capacity);

#endif
