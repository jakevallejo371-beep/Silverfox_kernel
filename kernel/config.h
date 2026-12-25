#ifndef CONFIG_H
#define CONFIG_H

// Pointers
#define nullptr                 0

// Core limits
#define X32_BIT_LIMIT           4294967296ULL
#define RING_BUFFER_SIZE        6
#define HISTORY_SIZE            64
#define COMMAND_SIZE            100

// VGA Display config
#define VGA_WIDTH               80
#define VGA_HEIGHT              25
#define CURSOR_START_REGISTER   0x0A
#define VGA_CTRL_PORT           0x3D4
#define VGA_DATA_PORT           0x3D5
#define VGA_CURSOR_HIGH         0x0E
#define VGA_CURSOR_LOW          0x0F

// Event types
typedef enum {
    KEY_NONE,
    KEY_CHARACTER,
    KEY_ARROW_UP,
    KEY_ARROW_DOWN,
    KEY_ARROW_LEFT,
    KEY_ARROW_RIGHT
} key_event;

// Keyboard interface
#define KEYBOARD_DATA_PORT      0x60
#define KEYBOARD_STATUS_PORT    0x64

// Keys with no symbol
#define UP_ARROW                0xA
#define DOWN_ARROW              0xB
#define LEFT_ARROW              0xC
#define RIGHT_ARROW             0xD
#define ARROW_ERROR             0xF

// Interrupt table gates
#define INT_GATE                0x8E
#define USER_GATE               0xEE

// Programmable Interrupt Controllers (PIC)
#define PIC1_COMMAND            0x20
#define PIC1_DATA               0x21
#define PIC2_COMMAND            0xA0
#define PIC2_DATA               0xA1

#define ICW1_INIT               0x10
#define ICW1_ICW4               0x01
#define ICW4_8086               0x01

// 16-Color VGA Palette Colors
#define HEX_BLACK               0x0
#define HEX_BLUE                0x1
#define HEX_GREEN               0x2
#define HEX_CYAN                0x3
#define HEX_RED                 0x4
#define HEX_MANGENTA            0x5
#define HEX_BROWN               0x6
#define HEX_LIGHT_GREY          0x7
#define HEX_DARK_GREY           0x8
#define HEX_LIGHT_BLUE          0x9
#define HEX_LIGHT_GREEN         0xA
#define HEX_LIGHT_CYAN          0xB
#define HEX_LIGHT_RED           0xC
#define HEX_LIGHT_MANGENTA      0xD
#define HEX_YELLOW              0xE
#define HEX_WHITE               0xF

// Programmable Interval Timer (PIT)
#define PIT_CHANNEL_0           0x40
#define PIT_COMMAND             0x43
#define PIT_FREQ                1193180

// Boot up
#define TOTAL_OP                12

// Disk driver
#define ATA_DATA                0x1F0
#define ATA_FEATURES            0x1F1
#define ATA_SECTOR_CNT          0x1F2
#define ATA_LBA_LOW             0x1F3
#define ATA_LBA_MID             0x1F4
#define ATA_LBA_HIGH            0x1F5
#define ATA_DRIVE_SEL           0x1F6
#define ATA_COMMAND             0x1F7
#define ATA_STATUS              0x1F7
#define LBA28                   0x0FFFFFFF

// Status Register Bits
#define ATA_STATUS_BSY  0x80  // Drive is busy
#define ATA_STATUS_DRQ  0x08  // Drive has data ready to transfer
#define ATA_STATUS_DF   0x20  // Drive fault error
#define ATA_STATUS_ERR  0x01  // General error

#endif // CONFIG_H