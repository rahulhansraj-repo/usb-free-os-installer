#ifndef DRIVE_SELECTION_STEP_H
#define DRIVE_SELECTION_STEP_H

#include "installer/iso_image.h"

char select_drive_step(unsigned long long partition_gigabytes, IsoImage *iso);

#endif
