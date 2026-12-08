#include "common.h"
#include "console/console_output.h"
#include "console/progress_bar.h"
#include "utilities/text_utilities.h"

#define REDRAW_INTERVAL_MILLISECONDS 100

static ULONGLONG last_draw_tick = 0;

static double calculate_bytes_per_second(const CopyProgress *progress)
{
    double seconds = (double)(GetTickCount64() - progress->start_tick) / 1000.0;
    return seconds > 1.0 ? (double)progress->copied_bytes / seconds : 0.0;
}

static int calculate_percent(const CopyProgress *progress)
{
    if (!progress->total_bytes) return 100;
    return (int)(progress->copied_bytes * 100 / progress->total_bytes);
}

static void format_time_remaining(const CopyProgress *progress, double bytes_per_second,
                                  char *text, size_t capacity)
{
    if (progress->copied_bytes >= progress->total_bytes) {
        snprintf(text, capacity, "0:00");
        return;
    }
    if (bytes_per_second <= 0.0) {
        snprintf(text, capacity, "-:--");
        return;
    }
    unsigned seconds = (unsigned)((double)(progress->total_bytes - progress->copied_bytes) / bytes_per_second);
    snprintf(text, capacity, "%u:%02u", seconds / 60, seconds % 60);
}

/* "  57%   5.2/ 9.0 GB    62 MB/s   1:01" */
static void format_progress_details(const CopyProgress *progress, char *details, size_t capacity)
{
    char time_remaining[16];
    double bytes_per_second = calculate_bytes_per_second(progress);
    format_time_remaining(progress, bytes_per_second, time_remaining, sizeof time_remaining);
    snprintf(details, capacity, "  %3d%%  %4.1f/%4.1f GB  %4.0f MB/s  %5s",
             calculate_percent(progress),
             bytes_to_gigabytes(progress->copied_bytes),
             bytes_to_gigabytes(progress->total_bytes),
             bytes_per_second / (double)BYTES_PER_MEBIBYTE,
             time_remaining);
}

static int calculate_filled_width(const CopyProgress *progress, int bar_width)
{
    if (!progress->total_bytes) return bar_width;
    int filled_width = (int)((double)progress->copied_bytes / (double)progress->total_bytes * bar_width);
    return filled_width > bar_width ? bar_width : filled_width;
}

static void append_repeated(char *text, size_t capacity, const char *glyph, int count)
{
    for (int index = 0; index < count; index++) strncat(text, glyph, capacity - strlen(text) - 1);
}

static void build_progress_bar_line(const CopyProgress *progress, const char *details, char *line, size_t capacity)
{
    int bar_width = SCREEN_WIDTH - (int)strlen(details);
    int filled_width = calculate_filled_width(progress, bar_width);
    snprintf(line, capacity, "\r" SCREEN_MARGIN COLOR_GREEN);
    append_repeated(line, capacity, "█", filled_width);
    strncat(line, COLOR_DIM, capacity - strlen(line) - 1);
    append_repeated(line, capacity, "░", bar_width - filled_width);
    strncat(line, COLOR_RESET COLOR_BOLD, capacity - strlen(line) - 1);
    strncat(line, details, capacity - strlen(line) - 1);
    strncat(line, COLOR_RESET, capacity - strlen(line) - 1);
}

void draw_copy_progress_bar_now(const CopyProgress *progress)
{
    char details[96], line[1024];
    if (!is_console_attached()) return;
    format_progress_details(progress, details, sizeof details);
    build_progress_bar_line(progress, details, line, sizeof line);
    print_formatted("%s", line);
    last_draw_tick = GetTickCount64();
}

void draw_copy_progress_bar(const CopyProgress *progress)
{
    if (GetTickCount64() - last_draw_tick < REDRAW_INTERVAL_MILLISECONDS) return;
    draw_copy_progress_bar_now(progress);
}

void clear_progress_bar(void)
{
    if (is_console_attached()) print_formatted("\r\x1b[2K");
}
