#ifndef BITLOCKER_H
#define BITLOCKER_H

int is_bitlocker_protection_on(char drive_letter);

int suspend_bitlocker_protection(char drive_letter, char *error);

int resume_bitlocker_protection(char drive_letter);

#endif
