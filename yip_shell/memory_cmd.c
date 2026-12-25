#include "memory_cmd.h"

#include <stddef.h>

#include "shell.h"
#include "../kernel/allocator.h"
#include "../drivers/video/vga.h"
#include "../kernel/kstr.h"

void cmd_test_alloc(void) {
    int* x = bump(&arena, sizeof(int));
    int* y = bump(&arena, sizeof(int));

    *x =1;
    *y =3;

    print("x = ");
    print(int_to_str(*x));
    print("\n");
    print("y = ");
    print(int_to_str(*y));
    print("\n");
}

void cmd_mem(void) {
    size_t free_bytes = arena.capacity - arena.offset;

    print("Total: ");
    print(int_to_str((int)arena.capacity));
    print("\nUsed: ");
    print(int_to_str((int)arena.offset));
    print("\nFree: ");
    print(int_to_str((int)free_bytes));
    print("\n\n");
}

void cmd_reset_bump(void) {
    bump_reset(&arena);
    print("bump allocator memory has been reset\n");
}

void cmd_malloc_test(void) {

    // Test if malloc() was succesful
    int* x = malloc(sizeof(int));
    int* y = malloc(sizeof(int));
    char* name = malloc(16);

    if (x == NULL || y == NULL || name == NULL)
    {
        printError("malloc failed\n");
        return;
    }


    // Test if data is valid
    *x = 12;
    *y = 8;

    print("x =");
    print(int_to_str(*x));
    print("\n");

    print("y =");
    print(int_to_str(*y));
    print("\n");

    int answer = *x + *y;

    if (answer != 20)
    {
        printError("calculation failed\n");
        return;
    }
    print("x + y =");
    print(int_to_str(answer));
    print("\n");

    // Test free()
    free(x);
    free(y);

    int* z = malloc(sizeof(int));
    if (z == NULL)
    {
        printError("allocator was unable to reuse memory\n");
        return;
    }
    free(z);

    // Test strings
    const char* text = "string_test_:3\n";
    size_t len =0;

    while (text[len] != '\0')
        len++;

    char* test = malloc(len + 1);

    for (size_t i=0; i < len; i++)
        test[i] = text[i];
    test[len] = '\0';

    print(test);
    free(test);

    print("Malloc was succesful!\n");
}

void cmd_alloc(int argc, const char** args) {
    if (0 == paraCheck(argc, args))
        return;

    if (argc == 0)
    {
        print("arguments: linear_test, check, reset, and malloc_test");
        return;
    }

    if (argc == 1)
    {
        if (strcmp(args[1], "linear_test"))
        {
            cmd_test_alloc();
        }
        else if (strcmp(args[1], "check"))
        {
            cmd_mem();
        }
        else if (strcmp(args[1], "reset"))
        {
            cmd_reset_bump();
        }
        else if (strcmp(args[1], "malloc_test"))
        {
            cmd_malloc_test();
        }
        else {
            printError("unknown argument\n");
        }
        return;
    }
}