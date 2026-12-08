/*
 * Step 2: show the drives and ask which one gives space for setup.
 */
#ifndef DRIVE_SELECTION_STEP_H
#define DRIVE_SELECTION_STEP_H

#include "installer/iso_image.h"

/* Returns the chosen drive letter, or closes the program if the user stops. */
char select_drive_step(unsigned long long partition_gigabytes, IsoImage *iso);

#endif
