#ifndef COMMAND_RUNNER_H
#define COMMAND_RUNNER_H

#include <stddef.h>

int  run_command(const char *command, char *output, size_t capacity);
int  run_powershell_script(const char *script, char *output, size_t capacity);

void escape_powershell_string(const char *input, char *output, size_t capacity);

#endif
