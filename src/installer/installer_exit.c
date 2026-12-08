#include "common.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "installer/installer_exit.h"

#define CLOSE_DELAY_MILLISECONDS 1500

void stop_and_close_installer(IsoImage *iso)
{
    unmount_iso_image(iso);
    print_formatted("\n");
    print_note(COLOR_DIM, "•", "Stopped. Nothing on this PC was changed.");
    print_formatted("\n");
    Sleep(CLOSE_DELAY_MILLISECONDS);
    exit(0);
}
