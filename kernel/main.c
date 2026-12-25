#include <stddef.h>
#include <stdint.h>

#include "../boot/multiboot.h"

#include "../drivers/input/keyboardDriver.h"
#include "../drivers/clock/timer.h"
#include "../drivers/video/vga.h"
#include "../drivers/storage/diskDriver.h"

#include "../hardware/acpi.h"
#include "../hardware/asm.h"

#include "allocator.h"
#include "config.h"
#include "file_sys.h"
#include "idt.h"
#include "kstr.h"
#include "memory.h"

#include "../yip_shell/shell.h"
#include "../yip_shell/terminal.h"


void main(unsigned magic, size_t info_addr) {
    if (magic != 0x2BADB002) return;
    
    multi_info_t* mbi = (multi_info_t*)info_addr;

    if (mbi->flags & 1)
    {
        uint32_t low = mbi->mem_lower;
        uint32_t upper  = mbi->mem_upper;

        g_memory.kib = low + upper;
        g_memory.kb = (g_memory.kib * 1024U) / 1000U;
        g_memory.mb = (g_memory.kib * 1024U) / 1000000U;
    }

    int count =0;

    clearScreen(0, NULL);
    printWarning("Booting...\n");

    printWarning("[Video] configuring display...\n");
    count += disableBlink();
    count += enableHardwareCursor(12, 13);

    printWarning("[Inturrupts] installing handlers...\n");
    count += set_intelException();
    count += set_function_idt(0x20, timer_isr, INT_GATE);
    count += fn_lidtr(idtr);
    //add keyboard to idt
    count += set_function_idt(0x21, keyboard_isr, INT_GATE);        
    count += init_timer(1000);
    //add test to idt
    count += set_function_idt(0x30, test_isr, INT_GATE);
    //add OOM to idt
    count += set_function_idt(0x32, OOM_isr, INT_GATE);
    count += install_bump();
    //add PIC_timer to idt
    count += pic_remap(0x20, 0x28);
    sti();

    printWarning("[Allocator] installing kernel heap...\n");
    count += heap_init();

    int error = (count - TOTAL_OP) * -1;

    print("Error: ");
    print(int_to_str(error));

    if (error != 0)
    {
        printError("\n{FAILED}\n");
        
        print("A system installation failed\nDo you wish to contine? [y/n]\n? ");
        char* buff = prompt();

        if (strcmp(buff, "y") || strcmp(buff, "Y"))
        {
            printTitle(0, NULL);
            terminal();
        }
        else if (strcmp(buff, "n") || strcmp(buff, "N"))
        {
            acpiPowerOff();
        } else {
            printWarning("Not an option\nShuting down\n");
            print("[ENTER]");
            prompt();
            acpiPowerOff();
        }

    } else {
        print("\n{OK}\n");

        printTitle(0, NULL);
        terminal();
    }
}