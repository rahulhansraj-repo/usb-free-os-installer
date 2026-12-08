/*
 * Recognises an Arch Linux ISO and reads its release from arch\version.
 */
#ifndef ARCH_ISO_H
#define ARCH_ISO_H

#include "installer/iso_image.h"

int recognizes_arch_iso(char drive_letter);
int read_arch_iso_details(IsoImage *iso, char *reason);

#endif
