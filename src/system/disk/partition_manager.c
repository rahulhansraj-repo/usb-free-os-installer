#include "common.h"
#include "system/disk/partition_manager.h"
#include "utilities/command_runner.h"
#include "utilities/text_utilities.h"

static char script_output[COMMAND_OUTPUT_CAPACITY];

static int parse_shrink_result(const char *output, unsigned long long *maximum_bytes, char *error)
{
    char size_text[64], minimum_text[64];
    if (find_key_value(output, "ERR", error, MESSAGE_CAPACITY)) return 0;
    if (!find_key_value(output, "SIZE", size_text, sizeof size_text) ||
        !find_key_value(output, "MIN", minimum_text, sizeof minimum_text)) {
        snprintf(error, MESSAGE_CAPACITY, "No partition information.");
        return 0;
    }
    unsigned long long size = strtoull(size_text, NULL, 10);
    unsigned long long minimum = strtoull(minimum_text, NULL, 10);
    *maximum_bytes = size > minimum ? size - minimum : 0;
    return 1;
}

int query_maximum_shrink_bytes(char drive_letter, unsigned long long *maximum_bytes, char *error)
{
    char script[1024];
    snprintf(script, sizeof script,
        "try {\r\n"
        "  $p = Get-Partition -DriveLetter %c\r\n"
        "  $s = Get-PartitionSupportedSize -DriveLetter %c\r\n"
        "  'SIZE=' + $p.Size\r\n"
        "  'MIN=' + $s.SizeMin\r\n"
        "} catch { 'ERR=' + $_.Exception.Message }\r\n", drive_letter, drive_letter);
    run_powershell_script(script, script_output, sizeof script_output);
    return parse_shrink_result(script_output, maximum_bytes, error);
}

static void build_create_partition_script(const PartitionPlan *plan, char *script, size_t capacity)
{
    snprintf(script, capacity,
        "$src = '%c'\r\n"
        "$dst = '%c'\r\n"
        "$label = '%s'\r\n"
        "$fs = '%s'\r\n"
        "$shrink = [UInt64]%llu\r\n"
        "$p = Get-Partition -DriveLetter $src\r\n"
        "$orig = [UInt64]$p.Size\r\n"
        "$new = [UInt64]([Math]::Floor(($orig - $shrink) / 1MB) * 1MB)\r\n"
        "$resized = $false\r\n"
        "$np = $null\r\n"
        "try {\r\n"
        "  Resize-Partition -DriveLetter $src -Size $new\r\n"
        "  $resized = $true\r\n"
        "  $np = New-Partition -DiskNumber $p.DiskNumber -Offset ($p.Offset + $new) -Size $shrink\r\n"
        "  $np | Format-Volume -FileSystem $fs -NewFileSystemLabel $label -Confirm:$false | Out-Null\r\n"
        "  $np | Set-Partition -NewDriveLetter $dst\r\n"
        "  'OK=1'\r\n"
        "} catch {\r\n"
        "  'ERR=' + $_.Exception.Message\r\n"
        "  try {\r\n"
        "    if ($np) { $np | Remove-Partition -Confirm:$false }\r\n"
        "    if ($resized) { Resize-Partition -DriveLetter $src -Size $orig }\r\n"
        "    'ROLLBACK=1'\r\n"
        "  } catch { 'ROLLBACK=0' }\r\n"
        "}\r\n",
        plan->source_drive, plan->setup_drive, plan->label, plan->file_system, plan->size_bytes);
}

static int parse_create_partition_result(const char *output, char *error, int *source_restored)
{
    char value[16];
    if (find_key_value(output, "OK", value, sizeof value)) return 1;
    if (!find_key_value(output, "ERR", error, MESSAGE_CAPACITY)) copy_first_line(output, error, MESSAGE_CAPACITY);
    *source_restored = !(find_key_value(output, "ROLLBACK", value, sizeof value) && value[0] == '0');
    return 0;
}

int create_setup_partition(const PartitionPlan *plan, char *error, int *source_restored)
{
    char script[4096];
    build_create_partition_script(plan, script, sizeof script);
    run_powershell_script(script, script_output, sizeof script_output);
    return parse_create_partition_result(script_output, error, source_restored);
}

int remove_setup_partition(char setup_drive, char source_drive, char *error)
{
    char script[2048], value[16];
    snprintf(script, sizeof script,
        "try {\r\n"
        "  Get-Partition -DriveLetter %c | Remove-Partition -Confirm:$false\r\n"
        "  $max = (Get-PartitionSupportedSize -DriveLetter %c).SizeMax\r\n"
        "  $cur = (Get-Partition -DriveLetter %c).Size\r\n"
        "  if ($max -gt $cur) { Resize-Partition -DriveLetter %c -Size $max }\r\n"
        "  'OK=1'\r\n"
        "} catch { 'ERR=' + $_.Exception.Message }\r\n",
        setup_drive, source_drive, source_drive, source_drive);
    run_powershell_script(script, script_output, sizeof script_output);
    if (find_key_value(script_output, "OK", value, sizeof value)) return 1;
    if (!find_key_value(script_output, "ERR", error, MESSAGE_CAPACITY))
        copy_first_line(script_output, error, MESSAGE_CAPACITY);
    return 0;
}

int volume_has_label(char drive_letter, const char *label)
{
    char root[4] = { drive_letter, ':', '\\', 0 }, volume_label[64] = "";
    if (!GetVolumeInformationA(root, volume_label, sizeof volume_label, NULL, NULL, NULL, NULL, 0)) return 0;
    return _stricmp(volume_label, label) == 0;
}
