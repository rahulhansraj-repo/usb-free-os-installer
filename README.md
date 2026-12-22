<p align="center">
  <img src="assets/banner.svg" alt="USB-Free OS Installer: install Windows or Linux without a USB drive" width="100%">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C-00B4D8?style=for-the-badge&logo=c&logoColor=white" alt="Language: C">
  <img src="https://img.shields.io/badge/Runs_on-Windows_10_%7C_11-3B82F6?style=for-the-badge" alt="Runs on Windows 10 and 11">
  <img src="https://img.shields.io/badge/Installs-8_systems-8B5CF6?style=for-the-badge" alt="Installs 8 operating systems">
  <img src="https://img.shields.io/badge/Dependencies-none-BE5AFF?style=for-the-badge" alt="No dependencies">
</p>

<p align="center">
  <b>Give it an ISO, pick a drive, restart.</b><br>
  A single small program that turns a long list of manual steps into one guided run.
</p>

<p align="center">
  <a href="#-see-it-work">Preview</a> &nbsp;•&nbsp;
  <a href="#-supported-systems">Supported systems</a> &nbsp;•&nbsp;
  <a href="#-how-it-works">How it works</a> &nbsp;•&nbsp;
  <a href="#-get-started">Get started</a> &nbsp;•&nbsp;
  <a href="#-inside-the-code">Inside the code</a>
</p>

---

## 🎬 See it work

<p align="center">
  <img src="assets/preview.svg" alt="The installer creating a partition and copying the files" width="760">
</p>

## 💡 Why I built it

Installing an operating system usually means finding a USB stick, erasing it, and writing the ISO to it. It can be done without one, but only by hand, and one wrong command can leave a PC that does not start properly.

| | By hand | With this app |
|---|---|---|
| 💾 **Make space** | Shrink, create and format in Disk Management | Pick a drive |
| 📦 **Copy the files** | Extract the ISO and hope nothing is missing | Copied, then compared with the ISO byte by byte |
| ⚙️ **Set up booting** | A dozen `bcdedit` commands with long IDs | Done for you, after a backup |
| ↩️ **If something fails** | Repair it yourself | Can undo its own changes |

## 💻 Supported systems

| System | ISO to use | Secure Boot | Status |
|---|---|---|---|
| ![Windows](https://img.shields.io/badge/Windows_10_%7C_11-0078D4?style=flat-square) | Standard | On or off | ✅ Started on real hardware |
| ![Ubuntu](https://img.shields.io/badge/Ubuntu-E95420?style=flat-square&logo=ubuntu&logoColor=white) | Desktop | On or off | ✅ Started on real hardware |
| ![Kali](https://img.shields.io/badge/Kali_Linux-557C94?style=flat-square&logo=kalilinux&logoColor=white) | Live | Off | ✅ Started on real hardware |
| ![Arch](https://img.shields.io/badge/Arch_Linux-1793D1?style=flat-square&logo=archlinux&logoColor=white) | Standard | Off | ✅ Started on real hardware |
| ![Mint](https://img.shields.io/badge/Linux_Mint-5FA83F?style=flat-square&logo=linuxmint&logoColor=white) | Standard | On or off | 🧪 Hardware test pending |
| ![Debian](https://img.shields.io/badge/Debian-A81D33?style=flat-square&logo=debian&logoColor=white) | Live | On or off | 🧪 Hardware test pending |
| ![Fedora](https://img.shields.io/badge/Fedora-3C6EB4?style=flat-square&logo=fedora&logoColor=white) | Live | On or off | 🧪 Hardware test pending |

The Linux systems need a UEFI PC. Windows also works on older BIOS PCs.

## 🔄 How it works

```mermaid
flowchart LR
    A([💿 ISO file]) --> B[Detect the<br/>system]
    B --> C[Shrink a drive<br/>and add a partition]
    C --> D[Copy and<br/>compare files]
    D --> E[Set a<br/>one-time boot]
    E --> F([🔁 Restart<br/>into setup])
    C -. fails .-> U[[Undo changes]]
    D -. fails .-> U
    E -. fails .-> U

    classDef start fill:#0E7490,stroke:#22D3EE,color:#fff
    classDef step fill:#3730A3,stroke:#818CF8,color:#fff
    classDef finish fill:#7E22CE,stroke:#D8B4FE,color:#fff
    classDef undo fill:#7F1D1D,stroke:#FCA5A5,color:#fff
    class A start
    class B,C,D,E step
    class F finish
    class U undo
```

**The key idea is the one-time boot.** The setup is used for the next restart only, and the normal boot order is never changed. If the setup does not start, restarting brings back your normal Windows.

| | Windows setup | Linux live systems |
|---|---|---|
| **Started by** | Windows Boot Manager | The PC's UEFI firmware |
| **One-time boot** | `bootsequence` | `BootNext` |
| **Partition** | NTFS | FAT32, plus NTFS when Kali or Debian has a file over 4 GB |

## 🛡️ Built to be safe

- 🔍 **Checks first.** The ISO, processor type, Secure Boot and free space are checked before the disk is changed.
- ✅ **Verifies every file.** Each copied file is read back from the disk and compared with the ISO.
- ↩️ **Cleans up after itself.** `--cleanup` removes the setup partition and boot entry, and gives the space back.
- 🔐 **Handles BitLocker.** Protection is paused for two restarts, then turns itself back on.
- 🔋 **Watches the battery.** It warns you before changing a drive on battery power.

> [!WARNING]
> This app changes disk partitions. Back up your important files first.

## 🚀 Get started

**Build it** with [MSYS2](https://www.msys2.org/) (UCRT64 GCC):

```bat
git clone https://github.com/rahulhansraj-repo/usb-free-os-installer.git
cd usb-free-os-installer
build.bat
```

**Run it**, and drag your ISO into the window when asked:

```bat
build\usb_free_os_installer.exe
```

**Remove the setup partition** when you no longer need it:

```bat
build\usb_free_os_installer.exe --cleanup
```

## 🧩 Inside the code

About 4,300 lines of C in 64 small modules, using only what Windows already includes.

```text
src/
├── main.c
├── console/              Screen, colours and progress bar
├── installer/
│   ├── steps/            Select ISO, select drive, prepare
│   ├── workflows/        The install and cleanup flows
│   └── cleanup/          Undo and leftover removal
├── operating_systems/    One folder per supported system
├── system/
│   ├── disk/             Partitions, ISO mounting, BitLocker
│   ├── files/            Copying and comparing
│   └── boot/             Boot entries
└── utilities/            Text, file and command helpers
```

**What it demonstrates**

- **Open for extension.** Every operating system implements one shared [interface](src/operating_systems/operating_system_installer.h), so adding another means a new folder and one line in the [registry](src/operating_systems/operating_system_registry.c).
- **Clear separation.** Copying files knows nothing about the screen; it only reports progress to whoever is listening.
- **Low-level Windows work.** Partitions, UEFI boot entries, boot configuration, virtual disks and unbuffered disk reads.

---

<p align="center">
  Designed and built by <a href="https://github.com/rahulhansraj-repo"><b>H Rahul Hansraj</b></a><br>
  ⭐ If you find this useful, a star is appreciated.
</p>
