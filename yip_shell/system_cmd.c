#include "system_cmd.h"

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


void shutdown(int argc, const char** args)
{
    if (voidarg(argc))
        return;

    printWarning("Are you sure you want to shutdown?\n");
    print("[y/n]: ");
    char *answer = prompt();
    if (strcmp(answer, "y") || strcmp(answer, "Y"))
    {
        commands = false;
        printWarning("System shuting down...");
        __asm__ volatile("cli");
        acpiPowerOff();
        printError("Error: failed to shutdown");
        return;
    }
    else if (strcmp(answer, "n") || strcmp(answer, "N"))
    {
        printWarning("canceling...\n");
        return;
    }
    else
    {
        printError("Invial responce\n");
        printWarning("canceling...\n");
    }
}

void printTitle(int argc, const char** args)
{
    if (voidarg(argc))
        return;

    print(
        "*--------------------------*\n"
        "SilverFox kernel - Yip shell\n"
        "*--------------------------*\n"
    );
}

void test_interrupt_handler_caller(int argc, const char** args)
{
    if (argc == 0)
    {
        print("Available interrupts:\n");
        print("  32 = timer\n");
        print("  33 = keyboard\n");
        print("  48 = test\n");
        print("  50 = OOM\n");
        return;
    }

    if (argc != 1)
    {
        printError("usage: interrupt <vector>\n");
        return;
    }

    int vector = str_to_int(args[1]);
    printWarning("Calling interrupt vector: ");
    print(args[1]);
    print("...\n");

    switch (vector)
    {
    case 48:
        trigger_interrupt(0x30);
        break;
    case 33:
        trigger_interrupt(0x21);
        break;
    case 32:
        trigger_interrupt(0x20);
        break;
    case 50:
        trigger_interrupt(0x32);
        break;

    default:
        printError("Couldn't find interrupt ");
        printError(args[1]);
        printError(" in IDT\n");
        break;
    }
}

void test_interrupt_handler_output(int argc, const char** args)
{
    if (voidarg(argc))
        return;

    print("interupt test succesful\n");
}

void reboot(int argc, const char** args) {
    if (voidarg(argc))
        return;

    printWarning("Are you sure you want to reboot?\n");
    print("[y/n]: ");
    char *answer = prompt();
    if (strcmp(answer, "y") || strcmp(answer, "Y"))
    {
        printWarning("rebooting down...");
        outb(0x64, 0xFE); // Pulse CPU reset line
    }
    else if (strcmp(answer, "n") || strcmp(answer, "N"))
    {
        printWarning("canceling...\n");
        return;
    }
    else
    {
        printError("Invial responce\n");
        printWarning("canceling...\n");
    }
}

void cmd_info(int argc, const char** args) {
    if (0 == paraCheck(argc, args))
    {
        print("Arguments: status, credit, and version\n");
    }

    if (strcmp((char *)args[1], "status"))
    {
        print(
            "Architecture:       i386\n"
            "PIC:                remaped\n"
            "Interrupts:         enabled\n"
            "keyboard driver:    endbled\n"
            "VGA dimensions:     80x25\n");
    }
    else if (strcmp((char *)args[1], "credit"))
    {
        print(
            "Dev name       | Worked on\n"
            "---------------|----------------\n"
            "Jacob Vallejo  | kernel, kernel entry point, vga functions, IDT,\n"
            "               | config, keyboard drivers, shell, terminal, \n"
            "               | string functions, event handlers: timer,\n"
        );
    }
    else if (strcmp((char *)args[1], "info"))
    {
        print(
            "     Silverfox::Alpha\n"
            "+------------------------+\n"
            "Version:               1.3\n"
            "CPU:                32-bit\n"
            "Bootloader:   Multiboot v1\n"
            "Kernel type:          .iso\n"
            "Languages:    C and x86-32\n"
            "Total lines of code: 2,474\n"
        );
    }
}