#ifndef DEBIAN_ISO_H
#define DEBIAN_ISO_H

#include "installer/iso_image.h"

int recognizes_debian_iso(char drive_letter);
int read_debian_iso_details(IsoImage *iso, char *reason);

#endif
