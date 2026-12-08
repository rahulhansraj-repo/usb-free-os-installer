/*
 * Recognises an Ubuntu (or Ubuntu flavour) ISO and reads its version
 * from .disk\info.
 */
#ifndef UBUNTU_ISO_H
#define UBUNTU_ISO_H

#include "installer/iso_image.h"

int recognizes_ubuntu_iso(char drive_letter);
int read_ubuntu_iso_details(IsoImage *iso, char *reason);

#endif
