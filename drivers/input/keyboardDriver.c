#include "keyboardDriver.h"
#include "asm.h"
#include "vga.h"
#include "kstr.h"

volatile char ring_buffer[6];

volatile int head_elemt = 0;
volatile int tail_elemt = 0;


void keyboard_handler(void) {
    ring_buffer[head_elemt] = inb(KEYBOARD_DATA_PORT);
    head_elemt = (head_elemt + 1) % RING_BUFFER_SIZE;
    
    //send the end of interrput
    outb(PIC1_COMMAND, 0x20);
};

char scancodeToASCII(unsigned char scancode) {
    static bool shift = false;
    static bool caps  = false;

    // lower case
    const char map[128] = {
        0,  0, '1','2','3','4','5','6','7','8','9','0','-','=',
        '\b','\t','q','w','e','r','t','y','u','i','o','p','[',']',
        '\n',0,'a','s','d','f','g','h','j','k','l',';','\'','`',
        0,'\\','z','x','c','v','b','n','m',',','.','/',0,0,0,
        ' ',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    };

    // upper case
    const char shift_map[128] = {
        0,  0, '!','@','#','$','%','^','&','*','(',')','_','+',
        '\b','\t','Q','W','E','R','T','Y','U','I','O','P','{','}',
        '\n',0,'A','S','D','F','G','H','J','K','L',':','"','~',
        0,'|','Z','X','C','V','B','N','M','<','>','?',0,0,0,
        ' ',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    };
    
    // Caps-lock
    const char cap_map[128] = {
        0,  0, '1','2','3','4','5','6','7','8','9','0','-','=',
        '\b','\t','Q','W','E','R','T','Y','U','I','O','P','[',']',
        '\n',0,'A','S','D','F','G','H','J','K','L',';','\'','`',
        0,'\\','Z','X','C','V','B','N','M',',','.','/',0,0,0,
        ' ',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    };

    static bool arrow = false;

    if (scancode == 0xE0)
    {
        arrow = true;
        return 0;
    }

    if (arrow)
    {
        unsigned char make = scancode & 0x7F;
        bool released = (scancode & 0x80) != 0;

        arrow = false;

        if (released)
            return 0;

        switch (make)
        {
        case 0x48: return KEY_ARROW_UP;
        case 0x50: return KEY_ARROW_DOWN;
        case 0x4B: return KEY_ARROW_LEFT;
        case 0x4D: return KEY_ARROW_RIGHT;
        default:   return 0;
        }
    }

    //if shift was released
    if (scancode & 0x80)
    {
        unsigned char releaseScancode = scancode & 0x7F;
        if (releaseScancode == 0x2A || releaseScancode == 0x36)
        {
            shift = false;
        }
        return 0;
    }

    //if shift pressed
    if (scancode == 0x2A || scancode == 0x36)
    {
        shift = true;
        return 0;
    }

    //cap lock released
    if (scancode & 0x80)
    {
        unsigned char releaseScancode = scancode & 0x7F;
        if (releaseScancode == 0x3A)
        {
            caps = false;  
        }
        return 0;
    }

    //cap lock pressed
    if (scancode == 0x3A)
    {
        caps = !caps;
        return 0;
    }

    // Return correct scancode map
    if (shift)
        return shift_map[scancode];
    else if (caps)
        return cap_map[scancode];
    else
        return map[scancode];
}

char* prompt(void) {
    static char keys[500];
    int keylen =0;
    int i = 0;
    char c = '\0';
    while (1)
    {
        if (i == 499)
        {
            printError("\nERROR: key array limit reached\n");
            return keys;
        }

        while (head_elemt == tail_elemt)
            hlt();

        c = scancodeToASCII(ring_buffer[tail_elemt]);
        tail_elemt = (tail_elemt + 1) % RING_BUFFER_SIZE;

        if (c <= 0) { continue; }

        // If new line entered, end function and return string
        if (c == '\n')
        {
            keys[i] = '\0';
            print("\n");
            return keys;
        }

        // Backspace
        if (c == '\b')
        {
            if (i > 0)
            {
                i--;
                keylen--;
                keys[i] = '\0';
                if  (cursor_x == 0)
                {
                    cursor_x = VGA_WIDTH -1;
                    cursor_y--;
                } else {
                    cursor_x--;
                }
                printCharCord(' ', cursor_x, cursor_y);
            }
            continue;
        }

        // Arrow movement 
        if (c == KEY_ARROW_LEFT)
        {
            if (i > 0)
            {
                i--;
                if  (cursor_x == 0)
                {
                    cursor_x = VGA_WIDTH -1;
                    cursor_y--;
                } else {
                    cursor_x--;
                }
                updateHardwareCursor(cursor_x, cursor_y);
            }
            continue;
        }

        if (c == KEY_ARROW_RIGHT)
        {
            if (i > keylen)
            {
                i++;
                if  (cursor_x == VGA_WIDTH -1)
                {
                    cursor_x = 0;
                    cursor_y++;
                } else {
                    cursor_x++;
                }
                updateHardwareCursor(cursor_x, cursor_y);
            }
            continue;
        }

        // If cursor is at 0 don't do backspace
        if (i <= keylen)
        {
            strinr(keys, 500, i, c);
        } else {
            keys[i] = c;
        }
        i++;
        keylen++;
        printChar(c);
    }
}