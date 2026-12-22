#include "common.h"
#include "system/disk/bitlocker.h"
#include "utilities/command_runner.h"
#include "utilities/text_utilities.h"

static char command_output[COMMAND_OUTPUT_CAPACITY];

int is_bitlocker_protection_on(char drive_letter)
{
    char script[1024], protection[16];
    snprintf(script, sizeof script,
        "try {\r\n"
        "  $v = Get-CimInstance -Namespace 'root\\cimv2\\Security\\MicrosoftVolumeEncryption' "
        "-ClassName Win32_EncryptableVolume -Filter \"DriveLetter='%c:'\"\r\n"
        "  'PROT=' + [int]$v.ProtectionStatus\r\n"
        "} catch { 'PROT=0' }\r\n", drive_letter);
    run_powershell_script(script, command_output, sizeof command_output);
    return find_key_value(command_output, "PROT", protection, sizeof protection) && atoi(protection) == 1;
}

int suspend_bitlocker_protection(char drive_letter, char *error)
{
    char command[128];
    snprintf(command, sizeof command, "manage-bde -protectors -disable %c: -RebootCount 2", drive_letter);
    if (run_command(command, command_output, sizeof command_output) == 0) return 1;
    copy_first_line(command_output, error, MESSAGE_CAPACITY);
    return 0;
}

int resume_bitlocker_protection(char drive_letter)
{
    char command[128];
    snprintf(command, sizeof command, "manage-bde -protectors -enable %c:", drive_letter);
    return run_command(command, command_output, sizeof command_output) == 0;
}
