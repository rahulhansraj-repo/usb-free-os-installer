#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "console/console_input.h"
#include "utilities/text_utilities.h"

void read_answer(const char *prompt, char *answer, size_t capacity)
{
    print_formatted(SCREEN_MARGIN COLOR_CYAN "► " COLOR_RESET COLOR_BOLD "%s" COLOR_RESET, prompt);
    if (!fgets(answer, (int)capacity, stdin)) answer[0] = 0;
    trim_whitespace(answer);
}

int ask_yes_or_no(const char *prompt)
{
    char answer[32];
    for (;;) {
        read_answer(prompt, answer, sizeof answer);
        if (answer[0] == 'y' || answer[0] == 'Y') return 1;
        if (answer[0] == 'n' || answer[0] == 'N') return 0;
        print_note(COLOR_YELLOW, "!", "Please type y or n.");
    }
}

void wait_for_enter_to_exit(void)
{
    char answer[8];
    print_formatted("\n" SCREEN_MARGIN COLOR_DIM "Press Enter to exit..." COLOR_RESET);
    if (!fgets(answer, sizeof answer, stdin)) answer[0] = 0;
}
