#ifndef MINT_ISO_H
#define MINT_ISO_H

#include "installer/iso_image.h"

int recognizes_mint_iso(char drive_letter);
int read_mint_iso_details(IsoImage *iso, char *reason);

#endif
