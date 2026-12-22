#include "common.h"
#include "system/disk/labeled_partitions.h"
#include "utilities/command_runner.h"
#include "utilities/text_utilities.h"

static char script_output[COMMAND_OUTPUT_CAPACITY];

static const char LIST_PARTITIONS_SCRIPT[] =
    "Get-Partition | Where-Object { -not $_.IsBoot -and -not $_.IsSystem } |\r\n"
    "  Sort-Object DiskNumber, Offset | ForEach-Object {\r\n"
    "    $v = $_ | Get-Volume -ErrorAction SilentlyContinue\r\n"
    "    if ($v -and $v.FileSystemLabel) {\r\n"
    "      $l = if ([int]$_.DriveLetter) { $_.DriveLetter } else { '-' }\r\n"
    "      'PART={0}|{1}|{2}|{3}|{4}' -f $_.DiskNumber, $_.PartitionNumber, $l, $_.Size, $v.FileSystemLabel\r\n"
    "    }\r\n"
    "  }\r\n"
    "'DONE=1'\r\n";

static int parse_partition_line(const char *line, LabeledPartition *partition)
{
    char letter = 0;
    memset(partition, 0, sizeof *partition);
    if (sscanf(line, "PART=%d|%d|%c|%llu|%32[^\r\n]", &partition->disk_number, &partition->partition_number,
               &letter, &partition->size_bytes, partition->label) != 5) return 0;
    partition->drive_letter = isalpha((unsigned char)letter) ? letter : 0;
    return 1;
}

int parse_labeled_partitions(const char *listing, LabeledPartition *partitions, int maximum)
{
    int count = 0;
    for (const char *line = strstr(listing, "PART="); line && count < maximum; line = strstr(line + 1, "PART="))
        if (parse_partition_line(line, &partitions[count])) count++;
    return count;
}

int list_labeled_partitions(LabeledPartition *partitions, int maximum)
{
    char finished[8];
    run_powershell_script(LIST_PARTITIONS_SCRIPT, script_output, sizeof script_output);
    if (!find_key_value(script_output, "DONE", finished, sizeof finished)) return -1;
    return parse_labeled_partitions(script_output, partitions, maximum);
}

static void build_remove_script(const LabeledPartition *partition, char *script, size_t capacity)
{
    char label[sizeof partition->label * 2];
    escape_powershell_string(partition->label, label, sizeof label);
    snprintf(script, capacity,
        "try {\r\n"
        "  $p = Get-Partition -DiskNumber %d -PartitionNumber %d\r\n"
        "  $v = $p | Get-Volume\r\n"
        "  if ($v.FileSystemLabel -ne '%s' -or $p.Size -ne %llu -or $p.IsBoot -or $p.IsSystem) {\r\n"
        "    throw 'The partition changed, so it was left alone.'\r\n"
        "  }\r\n"
        "  $start = [UInt64]$p.Offset\r\n"
        "  $end = [UInt64]($p.Offset + $p.Size)\r\n"
        "  $before = Get-Partition -DiskNumber $p.DiskNumber | Where-Object { $_.Offset -lt $start } |\r\n"
        "    Sort-Object Offset | Select-Object -Last 1\r\n"
        "  $p | Remove-Partition -Confirm:$false\r\n"
        "  'OK=1'\r\n"
        "  if ($before -and [int]$before.DriveLetter -and ($start - ($before.Offset + $before.Size)) -le 2MB -and\r\n"
        "      ($before | Get-Volume).FileSystem -eq 'NTFS') {\r\n"
        "    $maximum = [UInt64]($before | Get-PartitionSupportedSize).SizeMax\r\n"
        "    $target = [Math]::Min([UInt64]($end - $before.Offset), $maximum)\r\n"
        "    if ($target -gt $before.Size) { $before | Resize-Partition -Size $target; 'GROWN=' + $before.DriveLetter }\r\n"
        "  }\r\n"
        "} catch { 'ERR=' + $_.Exception.Message }\r\n",
        partition->disk_number, partition->partition_number, label, partition->size_bytes);
}

int remove_labeled_partition(const LabeledPartition *partition, char *grown_drive, char *error)
{
    char script[4096], value[16];
    build_remove_script(partition, script, sizeof script);
    run_powershell_script(script, script_output, sizeof script_output);

    *grown_drive = 0;
    if (find_key_value(script_output, "GROWN", value, sizeof value)) *grown_drive = value[0];
    if (find_key_value(script_output, "OK", value, sizeof value)) return 1;
    if (!find_key_value(script_output, "ERR", error, MESSAGE_CAPACITY))
        copy_first_line(script_output, error, MESSAGE_CAPACITY);
    return 0;
}
