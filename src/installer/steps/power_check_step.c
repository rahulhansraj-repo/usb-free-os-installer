#include "common.h"
#include "console/console_input.h"
#include "console/console_output.h"
#include "console/console_status.h"
#include "installer/installer_exit.h"
#include "installer/steps/power_check_step.h"
#include "system/system_information.h"

void check_power_step(IsoImage *iso)
{
    int charge_percent = 0;
    if (!is_running_on_battery(&charge_percent)) return;

    print_formatted("\n");
    print_note(COLOR_YELLOW, "!", "Running on battery (%d%%). Plug in the charger now.", charge_percent);
    if (!ask_yes_or_no("Continue? (y/n): ")) stop_and_close_installer(iso);
    if (is_running_on_battery(&charge_percent))
        print_note(COLOR_YELLOW, "!", "Still on battery. Do not let it run out.");
}
