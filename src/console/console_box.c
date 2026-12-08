#include "common.h"
#include "console/console_output.h"
#include "console/console_box.h"

const BoxStyle BOX_STYLE_LIGHT  = { "┌", "┐", "└", "┘", "─", "│", "├", "┤", "─" };
const BoxStyle BOX_STYLE_DOUBLE = { "╔", "╗", "╚", "╝", "═", "║", "╟", "╢", "─" };

static const BoxStyle *current_style = &BOX_STYLE_LIGHT;
static const char *current_border_color = COLOR_DIM;

void use_box_style(const BoxStyle *style, const char *border_color)
{
    current_style = style;
    current_border_color = border_color;
}

void use_default_box_style(void)
{
    use_box_style(&BOX_STYLE_LIGHT, COLOR_DIM);
}

static void print_border_line(const char *left, const char *fill, const char *right)
{
    print_formatted(SCREEN_MARGIN "%s%s", current_border_color, left);
    print_repeated(fill, SCREEN_WIDTH - 2);
    print_formatted("%s" COLOR_RESET "\n", right);
}

static void print_titled_top_border(const char *title)
{
    print_formatted(SCREEN_MARGIN "%s%s%s " COLOR_RESET COLOR_BOLD COLOR_WHITE "%s" COLOR_RESET "%s ",
                    current_border_color, current_style->top_left, current_style->horizontal,
                    title, current_border_color);
    print_repeated(current_style->horizontal, SCREEN_WIDTH - 5 - visible_length(title));
    print_formatted("%s" COLOR_RESET "\n", current_style->top_right);
}

void print_box_top(const char *title)
{
    if (title && *title) print_titled_top_border(title);
    else print_border_line(current_style->top_left, current_style->horizontal, current_style->top_right);
}

void print_box_bottom(void)
{
    print_border_line(current_style->bottom_left, current_style->horizontal, current_style->bottom_right);
}

void print_box_separator(void)
{
    print_border_line(current_style->separator_left, current_style->separator_horizontal,
                      current_style->separator_right);
}

static void print_box_row_text(const char *text)
{
    int padding = SCREEN_WIDTH - 4 - visible_length(text);
    print_formatted(SCREEN_MARGIN "%s%s" COLOR_RESET " %s" COLOR_RESET,
                    current_border_color, current_style->vertical, text);
    print_repeated(" ", padding > 0 ? padding : 0);
    print_formatted(" %s%s" COLOR_RESET "\n", current_border_color, current_style->vertical);
}

void print_box_row(const char *format, ...)
{
    char text[1024];
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(text, sizeof text, format, arguments);
    va_end(arguments);
    print_box_row_text(text);
}

void print_box_centered(const char *text)
{
    int inner_width = SCREEN_WIDTH - 2, length = visible_length(text);
    int left = length < inner_width ? (inner_width - length) / 2 : 0;
    int right = length < inner_width ? inner_width - length - left : 0;
    print_formatted(SCREEN_MARGIN "%s%s" COLOR_RESET, current_border_color, current_style->vertical);
    print_repeated(" ", left);
    print_formatted("%s" COLOR_RESET, text);
    print_repeated(" ", right);
    print_formatted("%s%s" COLOR_RESET "\n", current_border_color, current_style->vertical);
}

void print_box_key_value(const char *key, const char *format, ...)
{
    char value[512], text[1024];
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(value, sizeof value, format, arguments);
    va_end(arguments);
    snprintf(text, sizeof text, COLOR_DIM "%-12s" COLOR_RESET COLOR_WHITE "%s", key, value);
    print_box_row_text(text);
}
