#include "common.h"
#include "utilities/text_utilities.h"

#define ENTRY_IDENTIFIER_LENGTH 38   /* {xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx} */

void trim_whitespace(char *text)
{
    size_t length = strlen(text), start = 0;
    while (length && isspace((unsigned char)text[length - 1])) text[--length] = 0;
    while (text[start] && isspace((unsigned char)text[start])) start++;
    if (start) memmove(text, text + start, length - start + 1);
}

void strip_surrounding_quotes(char *text)
{
    size_t length = strlen(text);
    if (length >= 2 && (text[0] == '"' || text[0] == '\'') && text[length - 1] == text[0]) {
        memmove(text, text + 1, length - 2);
        text[length - 2] = 0;
    }
}

int contains_case_insensitive(const char *text, const char *search)
{
    size_t search_length = strlen(search);
    for (; *text; text++)
        if (_strnicmp(text, search, search_length) == 0) return 1;
    return 0;
}

/* Shortens "a-very-long-name.iso" to "a-very...me.iso" when it is too long. */
void shorten_text_in_middle(char *destination, size_t capacity, const char *source, int maximum_length)
{
    int length = (int)strlen(source);
    if (length <= maximum_length) {
        snprintf(destination, capacity, "%s", source);
        return;
    }
    int head = (maximum_length - 3) / 2;
    int tail = maximum_length - 3 - head;
    snprintf(destination, capacity, "%.*s...%s", head, source, source + length - tail);
}

void copy_first_line(const char *text, char *destination, size_t capacity)
{
    size_t length = 0;
    while (*text == '\r' || *text == '\n' || *text == ' ') text++;
    while (*text && *text != '\r' && *text != '\n' && length + 1 < capacity) destination[length++] = *text++;
    destination[length] = 0;
    if (!length) snprintf(destination, capacity, "No details were given.");
}

static const char *find_next_line(const char *line)
{
    const char *end = strchr(line, '\n');
    return end ? end + 1 : NULL;
}

/* Finds "KEY=value" at the start of a line. */
int find_key_value(const char *text, const char *key, char *value, size_t capacity)
{
    size_t key_length = strlen(key);
    for (const char *line = text; line && *line; line = find_next_line(line)) {
        if (strncmp(line, key, key_length) != 0 || line[key_length] != '=') continue;
        const char *source = line + key_length + 1;
        size_t length = 0;
        while (*source && *source != '\r' && *source != '\n' && length + 1 < capacity) value[length++] = *source++;
        value[length] = 0;
        return 1;
    }
    return 0;
}

static int matches_identifier_pattern(const char *start)
{
    static const int group_lengths[5] = { 8, 4, 4, 4, 12 };
    const char *cursor = start + 1;
    for (int group = 0; group < 5; group++) {
        for (int index = 0; index < group_lengths[group]; index++, cursor++)
            if (!isxdigit((unsigned char)*cursor)) return 0;
        if (*cursor != (group < 4 ? '-' : '}')) return 0;
        cursor++;
    }
    return 1;
}

/* Finds the first {xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx} in the text. */
int extract_entry_identifier(const char *text, char *identifier, size_t capacity)
{
    if (capacity <= ENTRY_IDENTIFIER_LENGTH) return 0;
    for (const char *start = strchr(text, '{'); start; start = strchr(start + 1, '{')) {
        if (!matches_identifier_pattern(start)) continue;
        memcpy(identifier, start, ENTRY_IDENTIFIER_LENGTH);
        identifier[ENTRY_IDENTIFIER_LENGTH] = 0;
        return 1;
    }
    return 0;
}

double bytes_to_gigabytes(unsigned long long bytes)
{
    return (double)bytes / (double)BYTES_PER_GIBIBYTE;
}
