#include "video_cmd.h"

#include <stddef.h>
#include <stdint.h>

#include "../drivers/clock/timer.h"
#include "../drivers/input/keyboardDriver.h"
#include "shell.h"
#include "../kernel/allocator.h"
#include "../drivers/video/vga.h"
#include "../kernel/kstr.h"
#include "../hardware/asm.h"
#include "../hardware/acpi.h"

void VGA_color(int argc, const char** args) {
    if (0 == paraCheck(argc, args))
    {
        print("Themes: default, dark, light, retro_green, retro_orange, and ash\n");
        return;
    }

        else if (strcmp((char *)args[1], "default"))
    {
        theme.back = HEX_BLACK;
        theme.fore = HEX_WHITE;
        theme.error = HEX_RED;
        theme.warning = HEX_YELLOW;
        theme.keyword = HEX_MANGENTA;
        clearScreen(0, NULL);
        printTitle(0, NULL);
    }

    else if (strcmp((char *)args[1], "dark"))
    {
        theme.back = HEX_BLACK;
        theme.fore = HEX_WHITE;
        theme.error = HEX_RED;
        theme.warning = HEX_YELLOW;
        theme.keyword = HEX_GREEN;
        clearScreen(0, NULL);
        printTitle(0, NULL);
    }

    else if (strcmp((char *)args[1], "light"))
    {
        theme.back = HEX_WHITE;
        theme.fore = HEX_BLACK;
        theme.error = HEX_RED;
        theme.warning = HEX_YELLOW;
        theme.keyword = HEX_GREEN;
        clearScreen(0, NULL);
        printTitle(0, NULL);
    }

    else if (strcmp((char *)args[1], "retro_green"))
    {
        theme.back = HEX_BLACK;
        theme.fore = HEX_GREEN;
        theme.error = HEX_RED;
        theme.warning = HEX_LIGHT_BLUE;
        theme.keyword = HEX_YELLOW;
        clearScreen(0, NULL);
        printTitle(0, NULL);
    }

    else if (strcmp((char *)args[1], "retro_orange"))
    {
        theme.back = HEX_BLACK;
        theme.fore = HEX_YELLOW;
        theme.error = HEX_RED;
        theme.warning = HEX_MANGENTA;
        theme.keyword = HEX_WHITE;
        clearScreen(0, NULL);
        printTitle(0, NULL);
    }

    else if (strcmp((char *)args[1], "ash"))
    {
        theme.back = HEX_LIGHT_GREY;
        theme.fore = HEX_BLACK;
        theme.error = HEX_RED;
        theme.warning = HEX_YELLOW;
        theme.keyword = HEX_WHITE;
        clearScreen(0, NULL);
        printTitle(0, NULL);
    }

    else
    {
        printError(args[1]);
        printError(" is not a theme\n");
    }
}