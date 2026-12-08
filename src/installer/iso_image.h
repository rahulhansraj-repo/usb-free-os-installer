/*
 * Validating, mounting and unmounting an ISO file. Recognising what is
 * inside is done by the operating system modules.
 * Every "reason" buffer must hold MESSAGE_CAPACITY characters.
 */
#ifndef ISO_IMAGE_H
#define ISO_IMAGE_H

#include "common.h"

struct OperatingSystemInstaller;

typedef struct IsoImage {
    char path[MAX_PATH];
    char mount_letter;          /* drive letter the ISO is mounted on       */
    int  mounted_by_installer;  /* 1 if this program mounted it             */
    char os_name[32];           /* "Windows 11", "Ubuntu 24.04"             */
    char details[128];          /* "Windows 11 Pro · build 26100"           */
    char warning[128];          /* optional note shown after detection      */
    unsigned long long size_bytes;
    const struct OperatingSystemInstaller *installer;
} IsoImage;

int  validate_iso_path(const char *path, IsoImage *iso, char *reason);
int  mount_iso_image(IsoImage *iso, char *reason);
void unmount_iso_image(IsoImage *iso);

#endif
