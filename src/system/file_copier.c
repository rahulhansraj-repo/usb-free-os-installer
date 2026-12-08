#include "common.h"
#include "system/file_copier.h"

#ifndef COPY_FILE_NO_BUFFERING
#define COPY_FILE_NO_BUFFERING 0x00001000
#endif

#define UNBUFFERED_COPY_THRESHOLD (256 * BYTES_PER_MEBIBYTE)

typedef struct {
    CopyProgress *progress;
    CopyProgressListener listener;
    const CopyTargets *targets;
    size_t source_root_length;      /* to rebuild relative paths */
} CopyJob;

typedef struct {
    unsigned long long threshold;
    unsigned long long small_files_bytes;
    unsigned long long large_files_bytes;
} SizeSplit;

typedef void (*FileSizeVisitor)(unsigned long long size, void *context);

/* Skips "." and "..", and links, which could loop back on themselves. */
static int is_navigation_entry(const WIN32_FIND_DATAA *entry)
{
    return strcmp(entry->cFileName, ".") == 0 || strcmp(entry->cFileName, "..") == 0
        || (entry->dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0;
}

static int is_folder_entry(const WIN32_FIND_DATAA *entry)
{
    return (entry->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

static unsigned long long get_entry_size(const WIN32_FIND_DATAA *entry)
{
    return ((unsigned long long)entry->nFileSizeHigh << 32) | entry->nFileSizeLow;
}

/* Returns 0 when the joined path would not fit. */
static int join_path(const char *folder, const char *name, char *path, size_t capacity)
{
    int length = snprintf(path, capacity, "%s\\%s", folder, name);
    return length > 0 && (size_t)length < capacity;
}

/* Calls visit() with the size of every file under the folder. */
static void visit_file_sizes(const char *folder, FileSizeVisitor visit, void *context)
{
    char pattern[MAX_PATH], subfolder[MAX_PATH];
    WIN32_FIND_DATAA entry;

    if (!join_path(folder, "*", pattern, sizeof pattern)) return;
    HANDLE search = FindFirstFileA(pattern, &entry);
    if (search == INVALID_HANDLE_VALUE) return;
    do {
        if (is_navigation_entry(&entry)) continue;
        if (!is_folder_entry(&entry)) visit(get_entry_size(&entry), context);
        else if (join_path(folder, entry.cFileName, subfolder, sizeof subfolder))
            visit_file_sizes(subfolder, visit, context);
    } while (FindNextFileA(search, &entry));
    FindClose(search);
}

static void add_to_total(unsigned long long size, void *context)
{
    *(unsigned long long *)context += size;
}

static void keep_largest(unsigned long long size, void *context)
{
    unsigned long long *largest = (unsigned long long *)context;
    if (size > *largest) *largest = size;
}

unsigned long long calculate_folder_size(const char *folder)
{
    unsigned long long total = 0;
    visit_file_sizes(folder, add_to_total, &total);
    return total;
}

unsigned long long find_largest_file_size(const char *folder)
{
    unsigned long long largest = 0;
    visit_file_sizes(folder, keep_largest, &largest);
    return largest;
}

static void add_to_size_split(unsigned long long size, void *context)
{
    SizeSplit *split = (SizeSplit *)context;
    if (size > split->threshold) split->large_files_bytes += size;
    else split->small_files_bytes += size;
}

void measure_folder_by_file_size(const char *folder, unsigned long long threshold,
                                 unsigned long long *small_files_bytes, unsigned long long *large_files_bytes)
{
    SizeSplit split = { threshold, 0, 0 };
    visit_file_sizes(folder, add_to_size_split, &split);
    *small_files_bytes = split.small_files_bytes;
    *large_files_bytes = split.large_files_bytes;
}

void start_copy_progress(CopyProgress *progress, unsigned long long total_bytes)
{
    memset(progress, 0, sizeof *progress);
    progress->total_bytes = total_bytes;
    progress->start_tick = GetTickCount64();
}

static DWORD CALLBACK report_copy_progress(LARGE_INTEGER file_size, LARGE_INTEGER transferred_bytes,
                                           LARGE_INTEGER stream_size, LARGE_INTEGER stream_transferred,
                                           DWORD stream_number, DWORD callback_reason,
                                           HANDLE source_file, HANDLE destination_file, LPVOID context)
{
    CopyJob *job = (CopyJob *)context;
    (void)file_size; (void)stream_size; (void)stream_transferred; (void)stream_number;
    (void)callback_reason; (void)source_file; (void)destination_file;
    job->progress->copied_bytes = job->progress->finished_files_bytes + (unsigned long long)transferred_bytes.QuadPart;
    if (job->listener) job->listener(job->progress);
    return PROGRESS_CONTINUE;
}

static int copy_single_file(const char *source, const char *destination, unsigned long long size, CopyJob *job)
{
    DWORD flags = size > UNBUFFERED_COPY_THRESHOLD ? COPY_FILE_NO_BUFFERING : 0;
    SetFileAttributesA(destination, FILE_ATTRIBUTE_NORMAL);
    if (!CopyFileExA(source, destination, report_copy_progress, job, NULL, flags)) {
        snprintf(job->progress->error, sizeof job->progress->error, "Could not copy %s (error %lu)",
                 source, (unsigned long)GetLastError());
        return 0;
    }
    SetFileAttributesA(destination, FILE_ATTRIBUTE_NORMAL);   /* ISO files are read-only */
    job->progress->finished_files_bytes += size;
    job->progress->copied_bytes = job->progress->finished_files_bytes;
    job->progress->copied_files++;
    return 1;
}

static int is_large_file(const CopyJob *job, unsigned long long size)
{
    return job->targets->large_file_destination && size > job->targets->large_file_threshold;
}

/* Creates every folder in the path up to the file name, e.g. "V:\live". */
static int create_parent_folders(const char *path)
{
    char folder[MAX_PATH];
    snprintf(folder, sizeof folder, "%s", path);
    for (char *separator = strchr(folder + 3, '\\'); separator; separator = strchr(separator + 1, '\\')) {
        *separator = 0;
        if (!CreateDirectoryA(folder, NULL) && GetLastError() != ERROR_ALREADY_EXISTS) return 0;
        *separator = '\\';
    }
    return 1;
}

/* Copies a file to the large-file destination at the same relative path. */
static int copy_large_file(const char *source, unsigned long long size, CopyJob *job)
{
    char destination[MAX_PATH];
    int length = snprintf(destination, sizeof destination, "%s%s",
                          job->targets->large_file_destination, source + job->source_root_length);
    if (length < 0 || (size_t)length >= sizeof destination || !create_parent_folders(destination)) {
        snprintf(job->progress->error, sizeof job->progress->error, "Could not prepare %s", source);
        return 0;
    }
    return copy_single_file(source, destination, size, job);
}

static int copy_folder_contents(const char *source, const char *destination, CopyJob *job);

static int copy_subfolder(const char *source, const char *destination, CopyJob *job)
{
    if (!CreateDirectoryA(destination, NULL) && GetLastError() != ERROR_ALREADY_EXISTS) {
        snprintf(job->progress->error, sizeof job->progress->error, "Could not create folder %s", destination);
        return 0;
    }
    return copy_folder_contents(source, destination, job);
}

static int copy_folder_entry(const char *source_folder, const char *destination_folder,
                             const WIN32_FIND_DATAA *entry, CopyJob *job)
{
    char source[MAX_PATH], destination[MAX_PATH];
    if (!join_path(source_folder, entry->cFileName, source, sizeof source) ||
        !join_path(destination_folder, entry->cFileName, destination, sizeof destination)) {
        snprintf(job->progress->error, sizeof job->progress->error, "Path too long: %s", entry->cFileName);
        return 0;
    }
    if (is_folder_entry(entry)) return copy_subfolder(source, destination, job);
    if (is_large_file(job, get_entry_size(entry))) return copy_large_file(source, get_entry_size(entry), job);
    return copy_single_file(source, destination, get_entry_size(entry), job);
}

static int copy_folder_contents(const char *source, const char *destination, CopyJob *job)
{
    char pattern[MAX_PATH];
    WIN32_FIND_DATAA entry;
    int succeeded = 1;

    HANDLE search = join_path(source, "*", pattern, sizeof pattern)
                  ? FindFirstFileA(pattern, &entry) : INVALID_HANDLE_VALUE;
    if (search == INVALID_HANDLE_VALUE) {
        snprintf(job->progress->error, sizeof job->progress->error, "Could not read %s", source);
        return 0;
    }
    do {
        if (!is_navigation_entry(&entry)) succeeded = copy_folder_entry(source, destination, &entry, job);
    } while (succeeded && FindNextFileA(search, &entry));
    FindClose(search);
    return succeeded;
}

int copy_folder_tree(const char *source, const CopyTargets *targets,
                     CopyProgress *progress, CopyProgressListener listener)
{
    CopyJob job = { progress, listener, targets, strlen(source) };
    return copy_folder_contents(source, targets->destination, &job);
}
