/*
 * Sizes used when planning the setup partition.
 */
#ifndef INSTALLER_SETTINGS_H
#define INSTALLER_SETTINGS_H

#define MINIMUM_PARTITION_GIGABYTES 8ULL   /* smallest setup partition                  */
#define EXTRA_PARTITION_GIGABYTES   2ULL   /* head-room on top of the ISO size          */
#define KEEP_FREE_GIGABYTES         5ULL   /* the shrunk drive must keep this much free */
#define DATA_PARTITION_EXTRA_GIGABYTES 1ULL /* head-room on the large-file partition    */

#endif
