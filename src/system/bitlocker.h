/*
 * Checks, pauses and resumes BitLocker protection on a drive.
 */
#ifndef BITLOCKER_H
#define BITLOCKER_H

int is_bitlocker_protection_on(char drive_letter);

/* Pauses protection for the next 2 restarts. "error" holds MESSAGE_CAPACITY. */
int suspend_bitlocker_protection(char drive_letter, char *error);

int resume_bitlocker_protection(char drive_letter);

#endif
