/*
 * Reading answers from the keyboard.
 */
#ifndef CONSOLE_INPUT_H
#define CONSOLE_INPUT_H

#include <stddef.h>

void read_answer(const char *prompt, char *answer, size_t capacity);
int  ask_yes_or_no(const char *prompt);
void wait_for_enter_to_exit(void);

#endif
