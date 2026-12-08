/*
 * Recognises a Windows 10/11 ISO and reads its version with DISM.
 */
#ifndef WINDOWS_ISO_H
#define WINDOWS_ISO_H

#include "installer/iso_image.h"

int recognizes_windows_iso(char drive_letter);
int read_windows_iso_details(IsoImage *iso, char *reason);

#endif
