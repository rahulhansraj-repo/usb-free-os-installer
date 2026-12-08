/*
 * Lists the fixed drives of this PC and finds free drive letters.
 */
#ifndef DRIVE_LIST_H
#define DRIVE_LIST_H

typedef struct {
    char letter;
    char label[64];
    char file_system[16];
    unsigned long long total_bytes;
    unsigned long long free_bytes;
    int is_system_drive;
} DriveInformation;

int                     list_fixed_drives(DriveInformation *drives, int maximum);
const DriveInformation *find_drive_by_letter(const DriveInformation *drives, int count, char letter);
char                    find_free_drive_letter(char excluded);

#endif
