#ifndef CONSOLE_STATUS_H
#define CONSOLE_STATUS_H

void print_section_header(int step_number, const char *title);

void print_row_label(const char *label);
void print_row_value(const char *label, const char *color, const char *value);
void print_note(const char *color, const char *symbol, const char *format, ...);

void begin_task(const char *format, ...);
void finish_task(int succeeded);
void finish_task_with_tag(const char *color, const char *tag);

#endif
