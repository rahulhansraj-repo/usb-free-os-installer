#ifndef ISO_MOUNTER_H
#define ISO_MOUNTER_H

#include "common.h"

char mount_iso_file(const char *path, HANDLE *mount);

void unmount_iso_file(HANDLE mount);

#endif
