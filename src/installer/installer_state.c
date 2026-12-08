#include "common.h"
#include "installer/installer_state.h"
#include "utilities/text_utilities.h"

#define STATE_TEXT_CAPACITY 4096

#define STATE_FOLDER_NAME        "UsbFreeInstaller"
#define LEGACY_STATE_FOLDER_NAME "UsblessOsInstaller" /* used briefly while the app had another name */

/* C:\ProgramData\<folder_name>\state.txt */
static void build_state_file_path_in(const char *folder_name, char *path, size_t capacity)
{
    char program_data[MAX_PATH] = "C:\\ProgramData";
    GetEnvironmentVariableA("ProgramData", program_data, sizeof program_data);
    snprintf(path, capacity, "%s\\%s\\state.txt", program_data, folder_name);
}

static void build_state_file_path(char *path, size_t capacity)
{
    char folder[MAX_PATH], program_data[MAX_PATH] = "C:\\ProgramData";
    GetEnvironmentVariableA("ProgramData", program_data, sizeof program_data);
    snprintf(folder, sizeof folder, "%s\\%s", program_data, STATE_FOLDER_NAME);
    CreateDirectoryA(folder, NULL);
    build_state_file_path_in(STATE_FOLDER_NAME, path, capacity);
}

static int read_state_file_at(const char *path, char *text, size_t capacity)
{
    FILE *file = fopen(path, "r");
    if (!file) return 0;
    size_t length = fread(text, 1, capacity - 1, file);
    fclose(file);
    text[length] = 0;
    return 1;
}

void save_installer_state(const InstallerState *state)
{
    char path[MAX_PATH];
    build_state_file_path(path, sizeof path);
    FILE *file = fopen(path, "w");
    if (!file) return;
    fprintf(file, "FAMILY=%s\nSOURCE=%c\nSETUP=%c\nLABEL=%s\nDATA=%c\nDATALABEL=%s\n"
                  "DEVGUID=%s\nLDRGUID=%s\nBITLOCKER=%d\nBACKUP=%s\nOS=%s\n",
            state->family,
            state->source_drive ? state->source_drive : '-',
            state->setup_drive ? state->setup_drive : '-',
            state->setup_label,
            state->data_drive ? state->data_drive : '-',
            state->data_label,
            state->ramdisk_entry, state->setup_entry,
            state->bitlocker_suspended, state->backup_path, state->os_name);
    fclose(file);
}

static int read_state_file(char *text, size_t capacity)
{
    char path[MAX_PATH];
    build_state_file_path(path, sizeof path);
    if (read_state_file_at(path, text, capacity)) return 1;
    /* A setup made by the briefly renamed app is still found, so it can be undone. */
    build_state_file_path_in(LEGACY_STATE_FOLDER_NAME, path, sizeof path);
    return read_state_file_at(path, text, capacity);
}

static char read_drive_value(const char *text, const char *key)
{
    char value[8];
    if (!find_key_value(text, key, value, sizeof value)) return 0;
    return isalpha((unsigned char)value[0]) ? value[0] : 0;
}

static void parse_installer_state(const char *text, InstallerState *state)
{
    char value[16];
    memset(state, 0, sizeof *state);
    find_key_value(text, "FAMILY", state->family, sizeof state->family);
    state->source_drive = read_drive_value(text, "SOURCE");
    state->setup_drive = read_drive_value(text, "SETUP");
    find_key_value(text, "LABEL", state->setup_label, sizeof state->setup_label);
    state->data_drive = read_drive_value(text, "DATA");
    find_key_value(text, "DATALABEL", state->data_label, sizeof state->data_label);
    find_key_value(text, "DEVGUID", state->ramdisk_entry, sizeof state->ramdisk_entry);
    find_key_value(text, "LDRGUID", state->setup_entry, sizeof state->setup_entry);
    find_key_value(text, "BACKUP", state->backup_path, sizeof state->backup_path);
    find_key_value(text, "OS", state->os_name, sizeof state->os_name);
    if (find_key_value(text, "BITLOCKER", value, sizeof value)) state->bitlocker_suspended = atoi(value);
}

int load_installer_state(InstallerState *state)
{
    char text[STATE_TEXT_CAPACITY];
    if (!read_state_file(text, sizeof text)) return 0;
    parse_installer_state(text, state);
    return 1;
}

void delete_installer_state(void)
{
    char path[MAX_PATH];
    build_state_file_path(path, sizeof path);
    DeleteFileA(path);
    build_state_file_path_in(LEGACY_STATE_FOLDER_NAME, path, sizeof path);
    DeleteFileA(path);
}
