#include "common.h"
#include "console/console_output.h"
#include "console/console_box.h"
#include "console/console_status.h"
#include "installer/installer_screens.h"
#include "system/system_information.h"
#include "utilities/text_utilities.h"

#define LOGO_ROWS 6
#define KEY_COLUMN_WIDTH 12

/* "USB FREE" in a block font, one array per letter. */
static const char *LETTER_U[LOGO_ROWS] = { "██╗   ██╗", "██║   ██║", "██║   ██║", "██║   ██║", "╚██████╔╝", " ╚═════╝ " };
static const char *LETTER_S[LOGO_ROWS] = { "███████╗", "██╔════╝", "███████╗", "╚════██║", "███████║", "╚══════╝" };
static const char *LETTER_B[LOGO_ROWS] = { "██████╗ ", "██╔══██╗", "██████╔╝", "██╔══██╗", "██████╔╝", "╚═════╝ " };
static const char *LETTER_F[LOGO_ROWS] = { "███████╗", "██╔════╝", "█████╗  ", "██╔══╝  ", "██║     ", "╚═╝     " };
static const char *LETTER_R[LOGO_ROWS] = { "██████╗ ", "██╔══██╗", "██████╔╝", "██╔══██╗", "██║  ██║", "╚═╝  ╚═╝" };
static const char *LETTER_E[LOGO_ROWS] = { "███████╗", "██╔════╝", "█████╗  ", "██╔══╝  ", "███████╗", "╚══════╝" };

/* Cyan to purple, top to bottom. */
static const int LOGO_GRADIENT[LOGO_ROWS][3] = {
    { 0, 225, 255 }, { 0, 195, 255 }, { 45, 165, 255 },
    { 95, 135, 255 }, { 145, 110, 255 }, { 190, 90, 255 }
};

static void print_logo(void)
{
    char line[1024];
    for (int row = 0; row < LOGO_ROWS; row++) {
        snprintf(line, sizeof line, "\x1b[38;2;%d;%d;%dm%s%s%s   %s%s%s%s",
                 LOGO_GRADIENT[row][0], LOGO_GRADIENT[row][1], LOGO_GRADIENT[row][2],
                 LETTER_U[row], LETTER_S[row], LETTER_B[row],
                 LETTER_F[row], LETTER_R[row], LETTER_E[row], LETTER_E[row]);
        print_box_centered(line);
    }
}

static void print_banner_title(void)
{
    print_box_centered(COLOR_BOLD COLOR_WHITE "O S   I N S T A L L E R");
    print_box_centered(COLOR_DIM "Install Windows or Linux without a USB drive");
}

static void print_banner_steps(void)
{
    print_box_centered(COLOR_CYAN "1" COLOR_RESET " Select ISO" COLOR_DIM "  ›  "
                       COLOR_CYAN "2" COLOR_RESET " Select drive" COLOR_DIM "  ›  "
                       COLOR_CYAN "3" COLOR_RESET " Prepare" COLOR_DIM "  ›  "
                       COLOR_CYAN "4" COLOR_RESET " Restart");
}

static void print_banner_system_information(int is_administrator)
{
    char information[512];
    snprintf(information, sizeof information,
             COLOR_DIM "Boot " COLOR_RESET COLOR_BOLD "%s" COLOR_RESET
             COLOR_DIM "     Admin " COLOR_RESET "%s%s" COLOR_RESET
             COLOR_DIM "     Windows on " COLOR_RESET COLOR_BOLD "%c:",
             is_uefi_firmware() ? "UEFI" : "BIOS",
             is_administrator ? COLOR_GREEN COLOR_BOLD : COLOR_YELLOW COLOR_BOLD,
             is_administrator ? "Yes" : "No",
             get_system_drive_letter());
    print_box_centered(information);
}

void show_banner(int is_administrator)
{
    clear_screen();
    print_formatted("\n");
    use_box_style(&BOX_STYLE_DOUBLE, COLOR_CYAN);
    print_box_top(NULL);
    print_box_centered("");
    print_logo();
    print_box_centered("");
    print_banner_title();
    print_box_centered("");
    print_box_separator();
    print_banner_steps();
    print_box_separator();
    print_banner_system_information(is_administrator);
    print_box_bottom();
    use_default_box_style();
}

void show_detected_operating_system(const IsoImage *iso)
{
    print_row_value("Detected system", COLOR_GREEN COLOR_BOLD, iso->os_name);
    print_note(COLOR_DIM, "└─", "%s", iso->details);
}

static void print_drive_row(const DriveInformation *drive)
{
    const char *note_color = drive->is_system_drive ? COLOR_CYAN : COLOR_DIM;
    const char *note = drive->is_system_drive ? "Windows" : (_stricmp(drive->file_system, "NTFS") ? drive->file_system : "");
    print_box_row(COLOR_BOLD "%c:" COLOR_RESET "     %-20.20s %7.1f GB %7.1f GB   %s%-8s",
                  drive->letter, drive->label[0] ? drive->label : "(no label)",
                  bytes_to_gigabytes(drive->total_bytes), bytes_to_gigabytes(drive->free_bytes),
                  note_color, note);
}

void show_drive_table(const DriveInformation *drives, int count)
{
    print_box_top("Drives on this PC");
    print_box_row(COLOR_DIM "%-6s %-20s %10s %10s   %-8s", "DRIVE", "LABEL", "SIZE", "FREE", "NOTE");
    for (int index = 0; index < count; index++) print_drive_row(&drives[index]);
    print_box_bottom();
}

void show_summary(const IsoImage *iso, const InstallerState *state, const PartitionLayout *layout)
{
    char file_name[64];
    const char *last_separator = strrchr(iso->path, '\\');
    shorten_text_in_middle(file_name, sizeof file_name, last_separator ? last_separator + 1 : iso->path,
                           SCREEN_WIDTH - 4 - KEY_COLUMN_WIDTH);

    print_box_top("Summary");
    print_box_key_value("System", "%s", iso->details);
    print_box_key_value("ISO file", "%s", file_name);
    print_box_key_value("Space from", "%c:  →  %llu GB", state->source_drive, total_layout_gigabytes(layout));
    print_box_key_value("New drive", "%c:  %s", layout->setup_drive, state->setup_label);
    if (layout->data_gigabytes)
        print_box_key_value("Data drive", "%c:  %s  (files over 4 GB)", layout->data_drive, state->data_label);
    print_box_key_value("Boot", "Next restart only (one-time)");
    print_box_bottom();
}

void show_final_screen(const char *os_name, const char *first_tip, const char *second_tip)
{
    char headline[128];
    snprintf(headline, sizeof headline, COLOR_BOLD COLOR_WHITE "Restart your laptop to install %s.", os_name);

    print_section_header(4, "RESTART");
    use_box_style(&BOX_STYLE_DOUBLE, COLOR_GREEN);
    print_box_top(NULL);
    print_box_centered(COLOR_BOLD COLOR_GREEN "ALL SET  ·  READY TO INSTALL");
    print_box_separator();
    print_box_centered(headline);
    print_box_centered("");
    print_box_row(COLOR_GREEN "•" COLOR_RESET "  %s", first_tip);
    print_box_row(COLOR_GREEN "•" COLOR_RESET "  %s", second_tip);
    print_box_row(COLOR_GREEN "•" COLOR_RESET "  Any issue? Hold the power button to restart;");
    print_box_row("   it will boot back into your normal Windows.");
    print_box_row(COLOR_GREEN "•" COLOR_RESET "  Undo later:  " COLOR_CYAN "usb_free_os_installer --cleanup");
    print_box_bottom();
    use_default_box_style();
    print_formatted("\n");
}

void show_cleanup_summary(const InstallerState *state)
{
    print_box_top("This will remove");
    if (state->setup_entry[0] || state->ramdisk_entry[0])
        print_box_key_value("Boot", "%s Setup boot entry", state->os_name[0] ? state->os_name : "Windows");
    if (state->setup_drive)
        print_box_key_value("Partition", "%c:  %s  (space goes back to %c:)",
                            state->setup_drive, state->setup_label, state->source_drive);
    if (state->data_drive)
        print_box_key_value("Partition", "%c:  %s  (space goes back to %c:)",
                            state->data_drive, state->data_label, state->source_drive);
    if (state->bitlocker_suspended)
        print_box_key_value("BitLocker", "Turned back on for %c:", get_system_drive_letter());
    print_box_bottom();
}
