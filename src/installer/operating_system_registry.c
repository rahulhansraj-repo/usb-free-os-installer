#include "common.h"
#include "installer/operating_system_installer.h"
#include "arch/arch_installer.h"
#include "kali/kali_installer.h"
#include "ubuntu/ubuntu_installer.h"
#include "windows/windows_installer.h"

/* Every supported operating system. Add new modules here. */
static const OperatingSystemInstaller *const SUPPORTED_INSTALLERS[] = {
    &WINDOWS_INSTALLER,
    &UBUNTU_INSTALLER,
    &KALI_INSTALLER,
    &ARCH_INSTALLER,
};

#define SUPPORTED_INSTALLER_COUNT (sizeof SUPPORTED_INSTALLERS / sizeof SUPPORTED_INSTALLERS[0])

const OperatingSystemInstaller *find_installer_for_iso(char drive_letter)
{
    for (size_t index = 0; index < SUPPORTED_INSTALLER_COUNT; index++)
        if (SUPPORTED_INSTALLERS[index]->recognizes_iso(drive_letter)) return SUPPORTED_INSTALLERS[index];
    return NULL;
}

/* State files from before Ubuntu support have no family: they are Windows. */
const OperatingSystemInstaller *find_installer_by_family(const char *family_key)
{
    for (size_t index = 0; index < SUPPORTED_INSTALLER_COUNT; index++)
        if (_stricmp(SUPPORTED_INSTALLERS[index]->family_key, family_key) == 0) return SUPPORTED_INSTALLERS[index];
    return &WINDOWS_INSTALLER;
}
