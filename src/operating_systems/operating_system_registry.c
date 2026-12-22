#include "common.h"
#include "operating_systems/operating_system_installer.h"
#include "operating_systems/arch/arch_installer.h"
#include "operating_systems/debian/debian_installer.h"
#include "operating_systems/fedora/fedora_installer.h"
#include "operating_systems/kali/kali_installer.h"
#include "operating_systems/mint/mint_installer.h"
#include "operating_systems/ubuntu/ubuntu_installer.h"
#include "operating_systems/windows/windows_installer.h"

static const OperatingSystemInstaller *const SUPPORTED_INSTALLERS[] = {
    &WINDOWS_INSTALLER,
    &MINT_INSTALLER,
    &UBUNTU_INSTALLER,
    &KALI_INSTALLER,
    &DEBIAN_INSTALLER,
    &FEDORA_INSTALLER,
    &ARCH_INSTALLER,
};

#define SUPPORTED_INSTALLER_COUNT (sizeof SUPPORTED_INSTALLERS / sizeof SUPPORTED_INSTALLERS[0])

const OperatingSystemInstaller *find_installer_for_iso(char drive_letter)
{
    for (size_t index = 0; index < SUPPORTED_INSTALLER_COUNT; index++)
        if (SUPPORTED_INSTALLERS[index]->recognizes_iso(drive_letter)) return SUPPORTED_INSTALLERS[index];
    return NULL;
}

static int has_partition_label(const OperatingSystemInstaller *installer, const char *label)
{
    for (const char *const *known = installer->partition_labels; *known; known++)
        if (_stricmp(*known, label) == 0) return 1;
    return 0;
}

int is_installer_partition_label(const char *label)
{
    for (size_t index = 0; index < SUPPORTED_INSTALLER_COUNT; index++)
        if (has_partition_label(SUPPORTED_INSTALLERS[index], label)) return 1;
    return 0;
}

const OperatingSystemInstaller *find_installer_by_family(const char *family_key)
{
    for (size_t index = 0; index < SUPPORTED_INSTALLER_COUNT; index++)
        if (_stricmp(SUPPORTED_INSTALLERS[index]->family_key, family_key) == 0) return SUPPORTED_INSTALLERS[index];
    return &WINDOWS_INSTALLER;
}
