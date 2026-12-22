#include "common.h"
#include "system/files/file_comparer.h"
#include "system/files/folder_walker.h"

#define COMPARE_BUFFER_BYTES (4 * 1024 * 1024)

typedef struct {
    CopyProgress *progress;
    CopyProgressListener listener;
    const CopyTargets *targets;
    size_t source_root_length;
    unsigned char *source_buffer;
    unsigned char *copy_buffer;
} CompareJob;

static HANDLE open_file_for_reading(const char *path, DWORD flags)
{
    return CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, flags, NULL);
}

static int read_exact_bytes(HANDLE file, unsigned char *buffer, DWORD request, DWORD expected)
{
    DWORD bytes_read = 0;
    return ReadFile(file, buffer, request, &bytes_read, NULL) && bytes_read == expected;
}

static int has_file_size(HANDLE file, unsigned long long size)
{
    LARGE_INTEGER actual_size;
    return GetFileSizeEx(file, &actual_size) && (unsigned long long)actual_size.QuadPart == size;
}

static void report_compared_bytes(CompareJob *job, DWORD bytes)
{
    job->progress->copied_bytes += bytes;
    if (job->listener) job->listener(job->progress);
}

static int have_same_content(HANDLE source, HANDLE copy, unsigned long long size, CompareJob *job)
{
    if (!has_file_size(source, size) || !has_file_size(copy, size)) return 0;
    for (unsigned long long remaining = size; remaining > 0; ) {
        DWORD expected = remaining < COMPARE_BUFFER_BYTES ? (DWORD)remaining : COMPARE_BUFFER_BYTES;
        if (!read_exact_bytes(source, job->source_buffer, COMPARE_BUFFER_BYTES, expected)) return 0;
        if (!read_exact_bytes(copy, job->copy_buffer, COMPARE_BUFFER_BYTES, expected)) return 0;
        if (memcmp(job->source_buffer, job->copy_buffer, expected) != 0) return 0;
        remaining -= expected;
        report_compared_bytes(job, expected);
    }
    return 1;
}

static int compare_two_files(const char *source_path, const char *copy_path, unsigned long long size, CompareJob *job)
{
    int identical = 0;
    HANDLE source = open_file_for_reading(source_path, FILE_FLAG_SEQUENTIAL_SCAN);
    HANDLE copy = open_file_for_reading(copy_path, FILE_FLAG_NO_BUFFERING);
    if (source != INVALID_HANDLE_VALUE && copy != INVALID_HANDLE_VALUE)
        identical = have_same_content(source, copy, size, job);
    if (source != INVALID_HANDLE_VALUE) CloseHandle(source);
    if (copy != INVALID_HANDLE_VALUE) CloseHandle(copy);
    return identical;
}

static int compare_visited_file(const char *path, unsigned long long size, void *context)
{
    CompareJob *job = (CompareJob *)context;
    const char *relative_path = path + job->source_root_length;
    char copy_path[MAX_PATH];
    int length = snprintf(copy_path, sizeof copy_path, "%s%s",
                          select_copy_destination(job->targets, size), relative_path);

    if (length < 0 || (size_t)length >= sizeof copy_path || !compare_two_files(path, copy_path, size, job)) {
        snprintf(job->progress->error, sizeof job->progress->error, "Not copied correctly: %s", relative_path);
        return 0;
    }
    job->progress->copied_files++;
    return 1;
}

static int run_compare_job(const char *source, CompareJob *job)
{
    if (visit_folder_files(source, compare_visited_file, job)) return 1;
    if (!job->progress->error[0])
        snprintf(job->progress->error, sizeof job->progress->error, "Could not read every file in %s", source);
    return 0;
}

int compare_folder_tree(const char *source, const CopyTargets *targets,
                        CopyProgress *progress, CopyProgressListener listener)
{
    unsigned char *buffers = VirtualAlloc(NULL, 2 * COMPARE_BUFFER_BYTES, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!buffers) {
        snprintf(progress->error, sizeof progress->error, "Not enough memory to compare files.");
        return 0;
    }
    CompareJob job = { progress, listener, targets, strlen(source), buffers, buffers + COMPARE_BUFFER_BYTES };
    int identical = run_compare_job(source, &job);
    VirtualFree(buffers, 0, MEM_RELEASE);
    return identical;
}
