/*
 * Framed boxes drawn with box-drawing characters.
 */
#ifndef CONSOLE_BOX_H
#define CONSOLE_BOX_H

typedef struct {
    const char *top_left, *top_right, *bottom_left, *bottom_right;
    const char *horizontal, *vertical;
    const char *separator_left, *separator_right, *separator_horizontal;
} BoxStyle;

extern const BoxStyle BOX_STYLE_LIGHT;
extern const BoxStyle BOX_STYLE_DOUBLE;

void use_box_style(const BoxStyle *style, const char *border_color);
void use_default_box_style(void);

void print_box_top(const char *title);
void print_box_bottom(void);
void print_box_separator(void);
void print_box_row(const char *format, ...);
void print_box_centered(const char *text);
void print_box_key_value(const char *key, const char *format, ...);

#endif
