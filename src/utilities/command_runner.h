/*
 * Runs external commands and PowerShell scripts and captures their output.
 */
#ifndef COMMAND_RUNNER_H
#define COMMAND_RUNNER_H

#include <stddef.h>

/* Both return the exit code. "output" may be NULL. The command passed to
 * run_command must not start with a quote character. */
int  run_command(const char *command, char *output, size_t capacity);
int  run_powershell_script(const char *script, char *output, size_t capacity);

/* Escapes text for use inside single quotes in PowerShell. */
void escape_powershell_string(const char *input, char *output, size_t capacity);

#endif
