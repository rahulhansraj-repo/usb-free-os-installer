/*
 * Ends the program when the user answers "n".
 */
#ifndef INSTALLER_EXIT_H
#define INSTALLER_EXIT_H

#include "installer/iso_image.h"

/* Unmounts the ISO (iso may be NULL), says nothing changed, and exits. */
void stop_and_close_installer(IsoImage *iso);

#endif
