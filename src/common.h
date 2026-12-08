/*
 * Shared includes and constants. Every source file includes this first.
 */
#ifndef COMMON_H
#define COMMON_H

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>

#define APPLICATION_TITLE        "USB-Free OS Installer"
#define BYTES_PER_MEBIBYTE       (1024ULL * 1024ULL)
#define BYTES_PER_GIBIBYTE       (1024ULL * BYTES_PER_MEBIBYTE)
#define COMMAND_OUTPUT_CAPACITY  (64 * 1024)

/* Every "error" or "reason" buffer passed between modules has this size. */
#define MESSAGE_CAPACITY         512

#endif
