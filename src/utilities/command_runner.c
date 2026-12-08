#include "common.h"
#include "utilities/command_runner.h"

static const char POWERSHELL_PREAMBLE[] =
    "$ProgressPreference = 'SilentlyContinue'\r\n"
    "$ErrorActionPreference = 'Stop'\r\n";

static void read_pipe_output(FILE *pipe, char *output, size_t capacity)
{
    char line[1024];
    size_t length = 0;
    while (fgets(line, sizeof line, pipe)) {
        size_t line_length = strlen(line);
        if (!output || length + line_length >= capacity) continue;
        memcpy(output + length, line, line_length + 1);
        length += line_length;
    }
}

int run_command(const char *command, char *output, size_t capacity)
{
    char full_command[8192];
    if (output && capacity) output[0] = 0;
    snprintf(full_command, sizeof full_command, "%s 2>&1", command);

    FILE *pipe = _popen(full_command, "r");
    if (!pipe) return -1;
    read_pipe_output(pipe, output, capacity);
    return _pclose(pipe);
}

static int write_temporary_script(const char *script, char *path, size_t capacity)
{
    char folder[MAX_PATH];
    GetTempPathA(MAX_PATH, folder);
    snprintf(path, capacity, "%susbfree_%lu.ps1", folder, (unsigned long)GetCurrentProcessId());

    FILE *file = fopen(path, "wb");
    if (!file) return 0;
    fputs(POWERSHELL_PREAMBLE, file);
    fputs(script, file);
    fclose(file);
    return 1;
}

static int run_powershell_file(const char *path, char *output, size_t capacity)
{
    char command[MAX_PATH + 160];
    snprintf(command, sizeof command,
             "powershell -NoProfile -NonInteractive -ExecutionPolicy Bypass -File \"%s\"", path);
    return run_command(command, output, capacity);
}

int run_powershell_script(const char *script, char *output, size_t capacity)
{
    char path[MAX_PATH + 32];
    if (output && capacity) output[0] = 0;
    if (!write_temporary_script(script, path, sizeof path)) return -1;
    int exit_code = run_powershell_file(path, output, capacity);
    DeleteFileA(path);
    return exit_code;
}

void escape_powershell_string(const char *input, char *output, size_t capacity)
{
    size_t length = 0;
    for (; *input && length + 2 < capacity; input++) {
        if (*input == '\'') output[length++] = '\'';
        output[length++] = *input;
    }
    output[length] = 0;
}
