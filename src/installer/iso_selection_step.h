/*
 * Step 1: ask for an ISO until a supported operating system ISO is opened.
 */
#ifndef ISO_SELECTION_STEP_H
#define ISO_SELECTION_STEP_H

#include "installer/iso_image.h"

/* Returns with the ISO mounted and iso->installer set, or closes the
 * program if the user stops. */
void select_iso_step(IsoImage *iso);

#endif
