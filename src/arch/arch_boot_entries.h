/*
 * Rewrites the copied Arch boot entries so they find the live system on
 * the setup partition.
 *
 * The ISO's entries look for the ISO itself, e.g.
 *     options archisobasedir=arch archisosearchuuid=2026-12-01-10-00-00-00
 * That ID no longer exists once the files are on a FAT32 partition, so
 * the media parameter is replaced with the partition's label:
 *     options archisobasedir=arch archisolabel=ARCH_LIVE
 */
#ifndef ARCH_BOOT_ENTRIES_H
#define ARCH_BOOT_ENTRIES_H

/* "error" holds MESSAGE_CAPACITY characters. */
int adapt_arch_boot_entries(char setup_drive, const char *setup_label, char *error);

#endif
