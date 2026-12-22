#include "common.h"
#include <virtdisk.h>
#include "system/disk/iso_mounter.h"

#define LETTER_WAIT_ATTEMPTS     100
#define LETTER_WAIT_MILLISECONDS 100

static const GUID MICROSOFT_STORAGE_VENDOR =
    { 0xEC984AEC, 0xA0F9, 0x47E9, { 0x90, 0x1F, 0x71, 0x41, 0x5A, 0x66, 0x34, 0x5B } };

static HANDLE open_iso_file(const char *path)
{
    VIRTUAL_STORAGE_TYPE storage_type = { VIRTUAL_STORAGE_TYPE_DEVICE_ISO, MICROSOFT_STORAGE_VENDOR };
    wchar_t wide_path[MAX_PATH];
    HANDLE mount = NULL;
    if (!MultiByteToWideChar(CP_ACP, 0, path, -1, wide_path, MAX_PATH)) return NULL;
    if (OpenVirtualDisk(&storage_type, wide_path, VIRTUAL_DISK_ACCESS_READ, OPEN_VIRTUAL_DISK_FLAG_NONE,
                        NULL, &mount) != ERROR_SUCCESS) return NULL;
    return mount;
}

static int read_device_name(HANDLE mount, char *name, size_t capacity)
{
    wchar_t physical_path[MAX_PATH];
    ULONG size = sizeof physical_path;
    if (GetVirtualDiskPhysicalPath(mount, &size, physical_path) != ERROR_SUCCESS) return 0;
    const wchar_t *separator = wcsrchr(physical_path, L'\\');
    return WideCharToMultiByte(CP_ACP, 0, separator ? separator + 1 : physical_path, -1,
                               name, (int)capacity, NULL, NULL) > 1;
}

static int attach_iso(HANDLE mount)
{
    return AttachVirtualDisk(mount, NULL, ATTACH_VIRTUAL_DISK_FLAG_READ_ONLY, 0, NULL, NULL) == ERROR_SUCCESS;
}

static int letter_belongs_to_device(char letter, const char *device_name)
{
    char drive[3] = { letter, ':', 0 }, target[MAX_PATH];
    if (!QueryDosDeviceA(drive, target, sizeof target)) return 0;
    const char *separator = strrchr(target, '\\');
    return separator && _stricmp(separator + 1, device_name) == 0;
}

static char find_device_letter(const char *device_name)
{
    for (char letter = 'A'; letter <= 'Z'; letter++)
        if (letter_belongs_to_device(letter, device_name)) return letter;
    return 0;
}

static char wait_for_device_letter(HANDLE mount)
{
    char device_name[MAX_PATH];
    for (int attempt = 0; attempt < LETTER_WAIT_ATTEMPTS; attempt++) {
        if (read_device_name(mount, device_name, sizeof device_name)) {
            char letter = find_device_letter(device_name);
            if (letter) return letter;
        }
        Sleep(LETTER_WAIT_MILLISECONDS);
    }
    return 0;
}

char mount_iso_file(const char *path, HANDLE *mount)
{
    char device_name[MAX_PATH], letter = 0;
    *mount = open_iso_file(path);
    if (!*mount) return 0;
    if (read_device_name(*mount, device_name, sizeof device_name) || attach_iso(*mount))
        letter = wait_for_device_letter(*mount);
    if (!letter) {
        unmount_iso_file(*mount);
        *mount = NULL;
    }
    return letter;
}

void unmount_iso_file(HANDLE mount)
{
    if (mount) CloseHandle(mount);
}
