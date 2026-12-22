#include "common.h"
#include <shellapi.h>
#include "system/system_information.h"
#include "utilities/command_runner.h"
#include "utilities/text_utilities.h"

#ifndef PROCESSOR_ARCHITECTURE_ARM64
#define PROCESSOR_ARCHITECTURE_ARM64 12
#endif

int is_running_as_administrator(void)
{
    BOOL is_member = FALSE;
    PSID administrators_group = NULL;
    SID_IDENTIFIER_AUTHORITY nt_authority = SECURITY_NT_AUTHORITY;
    if (AllocateAndInitializeSid(&nt_authority, 2, SECURITY_BUILTIN_DOMAIN_RID, DOMAIN_ALIAS_RID_ADMINS,
                                 0, 0, 0, 0, 0, 0, &administrators_group)) {
        CheckTokenMembership(NULL, administrators_group, &is_member);
        FreeSid(administrators_group);
    }
    return is_member;
}

int restart_as_administrator(const char *arguments)
{
    char program_path[MAX_PATH];
    GetModuleFileNameA(NULL, program_path, MAX_PATH);
    HINSTANCE result = ShellExecuteA(NULL, "runas", program_path, arguments, NULL, SW_SHOWNORMAL);
    return (INT_PTR)result > 32;
}

char get_system_drive_letter(void)
{
    char system_drive[8] = "C:";
    GetEnvironmentVariableA("SystemDrive", system_drive, sizeof system_drive);
    return (char)toupper((unsigned char)system_drive[0]);
}

int is_uefi_firmware(void)
{
    FIRMWARE_TYPE firmware_type = FirmwareTypeUnknown;
    if (!GetFirmwareType(&firmware_type)) return 1;
    return firmware_type == FirmwareTypeUefi;
}

int is_secure_boot_enabled(void)
{
    char output[512], value[16];
    run_powershell_script("try { 'SECUREBOOT=' + [int](Confirm-SecureBootUEFI) } catch { 'SECUREBOOT=0' }\r\n",
                          output, sizeof output);
    return find_key_value(output, "SECUREBOOT", value, sizeof value) && atoi(value) == 1;
}

int is_running_on_battery(int *charge_percent)
{
    SYSTEM_POWER_STATUS power;
    if (!GetSystemPowerStatus(&power) || power.ACLineStatus != 0) return 0;
    *charge_percent = power.BatteryLifePercent <= 100 ? power.BatteryLifePercent : 0;
    return 1;
}

static int is_processor_arm64(void)
{
    SYSTEM_INFO system_info;
    GetNativeSystemInfo(&system_info);
    return system_info.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_ARM64;
}

const char *get_required_boot_file(void)
{
    if (!is_uefi_firmware()) return "bootmgr";
    return is_processor_arm64() ? "efi\\boot\\bootaa64.efi" : "efi\\boot\\bootx64.efi";
}

void set_cancel_key_blocked(int blocked)
{
    SetConsoleCtrlHandler(NULL, blocked ? TRUE : FALSE);
}

void restart_computer(void)
{
    run_command("shutdown /r /t 5", NULL, 0);
}
