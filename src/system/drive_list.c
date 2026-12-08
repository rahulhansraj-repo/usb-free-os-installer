#include "common.h"
#include "system/drive_list.h"
#include "system/system_information.h"

static int is_drive_letter_used(DWORD used_letters, char letter)
{
    return (used_letters & (1u << (letter - 'A'))) != 0;
}

static int read_drive_information(char letter, DriveInformation *drive)
{
    char root[4] = { letter, ':', '\\', 0 };
    ULARGE_INTEGER available_bytes, total_bytes, free_bytes;

    if (GetDriveTypeA(root) != DRIVE_FIXED) return 0;
    memset(drive, 0, sizeof *drive);
    drive->letter = letter;
    if (!GetVolumeInformationA(root, drive->label, sizeof drive->label, NULL, NULL, NULL,
                               drive->file_system, sizeof drive->file_system)) return 0;
    if (!GetDiskFreeSpaceExA(root, &available_bytes, &total_bytes, &free_bytes)) return 0;
    drive->total_bytes = total_bytes.QuadPart;
    drive->free_bytes = free_bytes.QuadPart;
    drive->is_system_drive = letter == get_system_drive_letter();
    return 1;
}

int list_fixed_drives(DriveInformation *drives, int maximum)
{
    DWORD used_letters = GetLogicalDrives();
    int count = 0;
    for (char letter = 'C'; letter <= 'Z' && count < maximum; letter++)
        if (is_drive_letter_used(used_letters, letter) && read_drive_information(letter, &drives[count]))
            count++;
    return count;
}

const DriveInformation *find_drive_by_letter(const DriveInformation *drives, int count, char letter)
{
    for (int index = 0; index < count; index++)
        if (drives[index].letter == letter) return &drives[index];
    return NULL;
}

/* Prefers U:, otherwise the highest free letter from Z: down to D:.
 * "excluded" (0 for none) is a letter already planned for something else. */
char find_free_drive_letter(char excluded)
{
    DWORD used_letters = GetLogicalDrives();
    if (excluded) used_letters |= 1u << (excluded - 'A');
    if (!is_drive_letter_used(used_letters, 'U')) return 'U';
    for (char letter = 'Z'; letter >= 'D'; letter--)
        if (!is_drive_letter_used(used_letters, letter)) return letter;
    return 0;
}
