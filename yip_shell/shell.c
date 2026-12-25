#include <stddef.h>
#include <time.h>
#include "shell.h"
#include "acpi.h"
#include "asm.h"
#include "keyboardDriver.h"
#include "kstr.h"
#include "timer.h"
#include "vga.h"
#include "allocator.h"
#include "memory.h"

#include "memory_cmd.h"
#include "clock_cmd.h"
#include "system_cmd.h"

typedef void (*cmd_func)(int argc, const char** args);

#define cmd_count (sizeof(cmd_table) / sizeof(cmd_table[0]))

typedef struct
{
    const char *name;
    cmd_func fptr;
    bool args_flag;
    const char *outline;
} cmd_entry;

bool commands = true;

int paraCheck(int argc, const char** args) {
    if (argc > 0 && (args == NULL || args[0] == NULL))
    {
        printError("error: invalid parameters\n");
        return 0;
    }
    return 1;
}

bool voidarg(int argc) {
    if (argc != 0)
    {
        printError("Command doesn't take arguments");
        return true;
    } else
        return false;
}

// command tools

int history_cursor = 0;
char cmd_history[HISTORY_SIZE][COMMAND_SIZE];

void print_history(int argc, const char** args) {
    if (0 == paraCheck(argc, args))
    {
        int j = 1;
        for (int i = 0; i < HISTORY_SIZE; i++)
        {
            if (cmd_history[i][0] != '\0')
            {
                print(int_to_str(j));
                j++;
                print("] ");
                print(cmd_history[i]);
                print("\n");
            }
        }
    }
    else if (strcmp((char *)args[1], "cursor"))
    {
        print("DEBUG history_cursor = ");
        print(int_to_str(history_cursor));
        print("\n");
    }
}

void echo(int argc, const char** args)
{
    for (int i=1; i <= argc; i++)
    {
        print(args[i]);
        print(" ");
    }
    print("\n");
}



// Command look-up table
static const cmd_entry cmd_table[] = {
    {"help",       help,                          false, "[command_name] Displays information"},
    {"shutdown",   shutdown,                      false, "Shuts down the OS with Alias"},
    {"reboot",     reboot,                        false, "Reboots the system"},
    {"clear",      clearScreen,                   false, "Clears the screen"},
    {"logo",       printTitle,                    false, "Displays logo"},
    {"theme",      VGA_color,                     true,  "[THEME_NAME] Changes theme"},
    {"print",      echo,                          true,  "<text...> Prints the argument"},
    {"intr",       test_interrupt_handler_caller, false, "[INTERRUPT_NUM] Tells the CPU to do the interrpt in (integer)argument"},
    {"sys",        cmd_info,                      true,  "[ACTION] Prints info information about the computer/os"},
    {"history",    print_history,                 true,  "Shows command history"},
    {"wait",       cmd_sleep,                     true,  "<SECONDS> Wait for (seconds)argument"},
    {"date",       cmd_date,                      true,  "[set] prints or sets date"},
    {"time",       cmd_time,                      true,  "[set] prints or sets time"},
    {"mem",        cmd_alloc,                     true,  "[ACTION] Allocator settings"}
};

void help(int argc, const char** args)
{
    if (0 == paraCheck(argc, args))
        return;

    if (argc == 0)
    {
        for (size_t i = 0; i < cmd_count; i++)
        {
            print(cmd_table[i].name);
            print(" -> ");
            print(cmd_table[i].outline);
            print("\n");
        }
        return;
    }

    for (size_t i = 0; i < cmd_count; i++)
    {
        if (strcmp((char *)args[1], (char *)cmd_table[i].name))
        {
            print(cmd_table[i].outline);
            print("\n");
            return;
        }
    }
    printError("No command named ");
    printError(args[1]);
    printError(" found\n");
}

// decode commands to function pointer, argument strings and number of arguments

char* findCmd(char *input)
{
    if (input == NULL)
    {
        return NULL;
    }

    // Ignore commands with only spaces
    int space_c =0;
    for (int i=0; i < strlen(input); i++)
    {
        if (input[i] == ' ')
            space_c++;
    }
    if (space_c == strlen(input))
        return NULL;

    // Turn command string into tokens
    char* tokens[12];
    int tk_index =0;

    int i=0;
    bool is_word = false;
    while (input[i] != '\0')
    {
        if (input[i] == ' ')
        {
            input[i] = '\0';
            is_word = false;
        }
        else if (input[i] != ' ' && is_word == false)
        {
            tokens[tk_index] = &input[i];
            tk_index++;
            is_word = true;
        }
        i++;
    }

    if (tk_index == 0)
        return NULL;

    // Find token in cmd_table
    bool real_cmd = false;
    int count_cmd = cmd_count;
    for (int i=0; i < count_cmd; i++)
    {
        if (strcmp(tokens[0], cmd_table[i].name))
        {
            real_cmd = true;
            cmd_table[i].fptr(tk_index -1, (const char**)tokens);
            return NULL;
        }
    }

    if (!real_cmd)
        return "Error: unrecognized command :(";

    return NULL;
}