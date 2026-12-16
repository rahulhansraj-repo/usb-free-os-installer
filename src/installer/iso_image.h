#ifndef ISO_IMAGE_H
#define ISO_IMAGE_H

#include "common.h"

struct OperatingSystemInstaller;

typedef struct IsoImage {
    char path[MAX_PATH];
    char mount_letter;
    int  mounted_by_installer;
    char os_name[32];
    char details[128];
    char warning[128];
    unsigned long long size_bytes;
    const struct OperatingSystemInstaller *installer;
} IsoImage;

int  validate_iso_path(const char *path, IsoImage *iso, char *reason);
int  mount_iso_image(IsoImage *iso, char *reason);
void unmount_iso_image(IsoImage *iso);

#endif
