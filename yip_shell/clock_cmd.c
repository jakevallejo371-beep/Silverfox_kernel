#include "clock_cmd.h"

#include <stddef.h>
#include <stdint.h>

#include "../drivers/clock/timer.h"
#include "../drivers/input/keyboardDriver.h"
#include "shell.h"
#include "../kernel/allocator.h"
#include "../drivers/video/vga.h"
#include "../kernel/kstr.h"

void cmd_sleep(int argc, const char** args) {
    if (argc == 0)
    {
        return;
    }

    ticks = 0;
    uint32_t second_time = ((str_to_int(args[1])) * 1000) -2;

    while (ticks <= second_time) {}

    print("done\n");
}

struct date today = {3, 25, 2010};

void cmd_date(int argc, const char** args) {
    if (argc > 1)
    {
        printError("Error: too many arguments");
        return;
    }

    if (strcmp((char *)args[1], "set"))
    {
        print("Month: ");
        today.month = str_to_int((char *)prompt());

        print("Day: ");
        today.day = str_to_int((char *)prompt());

        print("Year: ");
        today.year = str_to_int((char *)prompt());
        print("\n");
    }
    else
    {
        print(int_to_str(today.month));
        print("/");
        print(int_to_str(today.day));
        print("/");
        print(int_to_str(today.year));
        print("\n");
    }
}

void cmd_time(int argc, const char** args)
{
    if (argc > 1)
    {
        printError("Error: too many arguments");
        return;
    }

    if (strcmp(args[1], "set"))
    {
        print("Hour: ");
        system_clock.hour = str_to_int((char *)prompt());

        print("Minute: ");
        system_clock.min = str_to_int((char *)prompt());

        print("Second: ");
        system_clock.sec = str_to_int((char *)prompt());
        print("\n");
    }
    else if (strcmp(args[1], "mti"))
    {
        print(int_to_str(system_clock.hour));
        print(":");
        print(int_to_str(system_clock.min));
    }
    else if (strcmp(args[1], "std"))
    {
        if (system_clock.hour > 12)
            print(int_to_str(system_clock.hour-12));
        else
            print(int_to_str(system_clock.hour));
        print(":");
        print(int_to_str(system_clock.min));
        if (system_clock.pm == true)
            print(" PM\n");
        else
            print(" AM\n");
    }
    else
    {
        print(int_to_str(system_clock.hour));
        print(":");
        print(int_to_str(system_clock.min));
        print(":");
        print(int_to_str(system_clock.sec));
        print(":");
        print(int_to_str(system_clock.mil));
        print(":");
        print(int_to_str(system_clock.mic));
        if (system_clock.pm == true)
            print(" PM\n");
        else
            print(" AM\n");
    }
}