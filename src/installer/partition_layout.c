#include "common.h"
#include "installer/installer_settings.h"
#include "installer/operating_system_installer.h"
#include "installer/partition_layout.h"
#include "system/drive_list.h"
#include "system/file_copier.h"

static unsigned long long round_up_to_gigabytes(unsigned long long bytes)
{
    return (bytes + BYTES_PER_GIBIBYTE - 1) / BYTES_PER_GIBIBYTE;
}

/* The ISO size rounded up, plus head-room, but never below the minimum. */
static unsigned long long calculate_single_partition_gigabytes(unsigned long long iso_bytes)
{
    unsigned long long gigabytes = round_up_to_gigabytes(iso_bytes) + EXTRA_PARTITION_GIGABYTES;
    return gigabytes < MINIMUM_PARTITION_GIGABYTES ? MINIMUM_PARTITION_GIGABYTES : gigabytes;
}

void plan_partition_sizes(const IsoImage *iso, PartitionLayout *layout)
{
    char root[4] = { iso->mount_letter, ':', 0 };
    unsigned long long small_files_bytes = 0, large_files_bytes = 0;

    memset(layout, 0, sizeof *layout);
    if (iso->installer->large_file_system)
        measure_folder_by_file_size(root, FAT32_MAXIMUM_FILE_BYTES, &small_files_bytes, &large_files_bytes);

    if (!large_files_bytes) {
        layout->setup_gigabytes = calculate_single_partition_gigabytes(iso->size_bytes);
        return;
    }
    layout->setup_gigabytes = round_up_to_gigabytes(small_files_bytes) + EXTRA_PARTITION_GIGABYTES;
    layout->data_gigabytes = round_up_to_gigabytes(large_files_bytes) + DATA_PARTITION_EXTRA_GIGABYTES;
}

unsigned long long total_layout_gigabytes(const PartitionLayout *layout)
{
    return layout->setup_gigabytes + layout->data_gigabytes;
}

int assign_partition_letters(PartitionLayout *layout)
{
    layout->setup_drive = find_free_drive_letter(0);
    if (!layout->setup_drive) return 0;
    if (!layout->data_gigabytes) return 1;
    layout->data_drive = find_free_drive_letter(layout->setup_drive);
    return layout->data_drive != 0;
}
