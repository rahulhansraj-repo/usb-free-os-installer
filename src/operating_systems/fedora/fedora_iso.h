#ifndef FEDORA_ISO_H
#define FEDORA_ISO_H

#include "installer/iso_image.h"

int recognizes_fedora_iso(char drive_letter);
int read_fedora_iso_details(IsoImage *iso, char *reason);

#endif
