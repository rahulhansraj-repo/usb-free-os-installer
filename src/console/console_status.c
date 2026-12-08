#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"

#define STATUS_TAG_WIDTH          6
#define SPINNER_FRAME_MILLISECONDS 110

static volatile LONG spinner_running = 0;
static HANDLE spinner_thread = NULL;

void print_section_header(int step_number, const char *title)
{
    char heading[128];
    if (step_number > 0) snprintf(heading, sizeof heading, " STEP %d/4 · %s ", step_number, title);
    else snprintf(heading, sizeof heading, " %s ", title);
    print_formatted("\n" SCREEN_MARGIN COLOR_CYAN "■" COLOR_RESET COLOR_BOLD COLOR_CYAN "%s" COLOR_RESET COLOR_DIM,
                    heading);
    print_repeated("─", SCREEN_WIDTH - 1 - visible_length(heading));
    print_formatted(COLOR_RESET "\n\n");
}

/* Prints "label ··········· " and leaves room for a 6-column tag. */
void print_row_label(const char *label)
{
    int dots = SCREEN_WIDTH - visible_length(label) - STATUS_TAG_WIDTH - 2;
    print_formatted(SCREEN_MARGIN "%s " COLOR_DIM, label);
    print_repeated("·", dots > 1 ? dots : 1);
    print_formatted(COLOR_RESET " ");
}

/* Prints "label ··········· value" with the value right-aligned. */
void print_row_value(const char *label, const char *color, const char *value)
{
    int dots = SCREEN_WIDTH - visible_length(label) - visible_length(value) - 2;
    print_formatted(SCREEN_MARGIN "%s " COLOR_DIM, label);
    print_repeated("·", dots > 1 ? dots : 1);
    print_formatted(COLOR_RESET " %s%s" COLOR_RESET "\n", color, value);
}

static void print_note_line(const char *color, const char *symbol, const char *line, int is_first_line)
{
    if (is_first_line) {
        print_formatted(SCREEN_MARGIN "  %s%s %s" COLOR_RESET "\n", color, symbol, line);
        return;
    }
    print_formatted(SCREEN_MARGIN "  ");
    print_repeated(" ", visible_length(symbol));
    print_formatted(" %s%s" COLOR_RESET "\n", color, line);
}

/* Prints an indented note, word-wrapped to the screen width. */
void print_note(const char *color, const char *symbol, const char *format, ...)
{
    char text[2048], line[1024] = "";
    int available_width = SCREEN_WIDTH - 3 - visible_length(symbol);
    int line_width = 0, is_first_line = 1;
    va_list arguments;

    va_start(arguments, format);
    vsnprintf(text, sizeof text, format, arguments);
    va_end(arguments);

    for (char *word = strtok(text, " "); word; word = strtok(NULL, " ")) {
        int word_width = visible_length(word);
        if (line_width > 0 && line_width + 1 + word_width > available_width) {
            print_note_line(color, symbol, line, is_first_line);
            is_first_line = 0;
            line[0] = 0;
            line_width = 0;
        }
        if (line_width > 0) {
            strncat(line, " ", sizeof line - strlen(line) - 1);
            line_width++;
        }
        strncat(line, word, sizeof line - strlen(line) - 1);
        line_width += word_width;
    }
    print_note_line(color, symbol, line, is_first_line);
}

static DWORD WINAPI spinner_thread_procedure(LPVOID unused)
{
    static const char *frames[] = { "[=   ]", "[==  ]", "[=== ]", "[ ===]", "[  ==]", "[   =]", "[    ]" };
    int frame = 0;
    (void)unused;
    while (spinner_running) {
        print_formatted(COLOR_CYAN "%s" COLOR_RESET "\b\b\b\b\b\b", frames[frame++ % 7]);
        Sleep(SPINNER_FRAME_MILLISECONDS);
    }
    return 0;
}

static void start_spinner(void)
{
    if (!is_console_attached()) return;
    hide_cursor();
    spinner_running = 1;
    spinner_thread = CreateThread(NULL, 0, spinner_thread_procedure, NULL, 0, NULL);
}

static void stop_spinner(void)
{
    if (!spinner_thread) return;
    spinner_running = 0;
    WaitForSingleObject(spinner_thread, INFINITE);
    CloseHandle(spinner_thread);
    spinner_thread = NULL;
    show_cursor();
}

void begin_task(const char *format, ...)
{
    char label[256];
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(label, sizeof label, format, arguments);
    va_end(arguments);
    print_row_label(label);
    start_spinner();
}

void finish_task(int succeeded)
{
    if (succeeded) finish_task_with_tag(COLOR_GREEN, "[ OK ]");
    else finish_task_with_tag(COLOR_RED, "[FAIL]");
}

void finish_task_with_tag(const char *color, const char *tag)
{
    stop_spinner();
    print_formatted("%s%s" COLOR_RESET "\n", color, tag);
}
