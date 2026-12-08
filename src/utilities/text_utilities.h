/*
 * Small text helpers with no knowledge of the installer.
 */
#ifndef TEXT_UTILITIES_H
#define TEXT_UTILITIES_H

#include <stddef.h>

void   trim_whitespace(char *text);
void   strip_surrounding_quotes(char *text);
int    contains_case_insensitive(const char *text, const char *search);
void   shorten_text_in_middle(char *destination, size_t capacity, const char *source, int maximum_length);
void   copy_first_line(const char *text, char *destination, size_t capacity);
int    find_key_value(const char *text, const char *key, char *value, size_t capacity);
int    extract_entry_identifier(const char *text, char *identifier, size_t capacity);
double bytes_to_gigabytes(unsigned long long bytes);

#endif
