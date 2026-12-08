/*
 * Section headers, "label ····· [ OK ]" status rows and short notes.
 */
#ifndef CONSOLE_STATUS_H
#define CONSOLE_STATUS_H

/* step_number 0 prints the title without "STEP n/4". */
void print_section_header(int step_number, const char *title);

void print_row_label(const char *label);
void print_row_value(const char *label, const char *color, const char *value);
void print_note(const char *color, const char *symbol, const char *format, ...);

/* begin_task prints the row label and animates it until a finish call. */
void begin_task(const char *format, ...);
void finish_task(int succeeded);
void finish_task_with_tag(const char *color, const char *tag);

#endif
