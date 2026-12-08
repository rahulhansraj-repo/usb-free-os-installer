/*
 * Checks shared by the Linux live ISO modules (Ubuntu, Kali).
 */
#ifndef LINUX_LIVE_MEDIA_H
#define LINUX_LIVE_MEDIA_H

#include <stddef.h>

/* First line of .disk\info, which names the distribution and version. */
int read_disk_information(char drive_letter, char *text, size_t capacity);

/* The part of .disk\info before " - Release ..." / " - Official ...". */
void build_live_media_details(const char *disk_information, char *details, size_t capacity);

/* The setup partition is FAT32, whose largest file is 4 GiB minus one byte. */
int fits_on_fat32(char drive_letter);

/* For distributions whose boot files are not signed for Secure Boot
 * (Kali, Arch): needs UEFI with Secure Boot off. "reason" holds
 * MESSAGE_CAPACITY characters. */
int check_unsigned_linux_firmware(const char *distribution_name, char *reason);

#endif
