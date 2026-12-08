/*
 * Recognises a Kali Linux Live ISO and reads its version from .disk\info.
 */
#ifndef KALI_ISO_H
#define KALI_ISO_H

#include "installer/iso_image.h"

int recognizes_kali_iso(char drive_letter);
int read_kali_iso_details(IsoImage *iso, char *reason);

#endif
