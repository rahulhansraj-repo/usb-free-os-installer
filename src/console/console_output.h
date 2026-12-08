/*
 * Low-level console output: UTF-8 text, colours and cursor control.
 * Every line on screen is SCREEN_WIDTH columns wide after SCREEN_MARGIN.
 */
#ifndef CONSOLE_OUTPUT_H
#define CONSOLE_OUTPUT_H

#define SCREEN_WIDTH  66
#define SCREEN_MARGIN "   "

#define COLOR_RESET  "\x1b[0m"
#define COLOR_BOLD   "\x1b[1m"
#define COLOR_DIM    "\x1b[90m"
#define COLOR_RED    "\x1b[91m"
#define COLOR_GREEN  "\x1b[92m"
#define COLOR_YELLOW "\x1b[93m"
#define COLOR_CYAN   "\x1b[96m"
#define COLOR_WHITE  "\x1b[97m"

void initialize_console(void);
int  is_console_attached(void);
int  visible_length(const char *text);
void print_formatted(const char *format, ...);
void print_repeated(const char *glyph, int count);
void clear_screen(void);
void hide_cursor(void);
void show_cursor(void);

#endif
