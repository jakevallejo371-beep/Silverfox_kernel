#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#include "allocator.h"
#include "asm.h"
#include "vga.h"
#include "kstr.h"


void bump_init(bump_allocator* arena, void* backing_buffer, size_t cap) {
    arena->buffer = (uint8_t*)backing_buffer;
    arena->capacity = cap;
    arena->offset = 0;
}

// Bump allocator

static uint8_t memory[4096];
bump_allocator arena;

int install_bump(void) {
    bump_init(&arena, memory, sizeof(memory));
    return 1;
}

void* bump(bump_allocator* arena, size_t bytes) {
    if (bytes > arena->capacity - arena->offset)
    {
        trigger_interrupt(0x32);
        return NULL;
    }

    void* ptr = arena->buffer + arena->offset;
    arena->offset += bytes;
    return ptr;
}

void bump_reset(bump_allocator* arena) {
    arena->offset =0;
}

void OOM_handler(void) {
    print("Interrupt: Out of memory!\n");
}

// Kernel Heap

#define HEAP_SIZE  2000
#define BLOCK_SIZE 16

static uint8_t kerHeap[HEAP_SIZE];

block_t *first = NULL;

int heap_init(void) {
    first = (block_t* )kerHeap;

    first->magic = 0xDEADBEEF;
    first->used = false;
    first->block_count = HEAP_SIZE / BLOCK_SIZE;
    first->next = NULL;
    first->prev = NULL;

    return 1;
}

block_t *findRemainder(block_t *block_whole, size_t blocks_needed) {
    return (block_t *)((uint8_t *)block_whole + sizeof(block_t) + blocks_needed * BLOCK_SIZE);
}

void* blockData(block_t* block) {
    return (void *)((uint8_t *)block + sizeof(block_t));
}

block_t* blockHeader(void* data) {
    return (block_t *)((uint8_t *)data - sizeof(block_t));
}

void* malloc(size_t data_bytes) {
    size_t needed_blocks = (data_bytes + BLOCK_SIZE - 1) / BLOCK_SIZE;

    block_t* current = first;    //begin at the start of the heap

    //int i=0;
    //print("Starting search...\n");
    while (current != NULL)
    {
        //print("Loop");
        //print(int_to_str(i));
        if (current->used == false && current->block_count >= needed_blocks)
        {
            if (current->block_count > needed_blocks)
            {
                //print("Found block\n!");
                /* Create remainder block
                [        current        ]

                         becomes:

                [ current ] [ remainder ] */

                //print("Spliting block\n");
                block_t* remainder = findRemainder(current, needed_blocks);

                //print("Configering block\n");
                remainder->magic = 0xDEADBEEF;
                remainder->used = false;
                remainder->block_count = current->block_count - needed_blocks;
                remainder->next = current->next;
                remainder->prev = current;

                //print("Configering blocks around\n");
                // set block after remainder to block.prev = remainder
                if (current->next != NULL)
                    current->next->prev = remainder;
                current->next = remainder;
                current->block_count = needed_blocks;
            }
            current->used = true;

            return blockData(current);
        }
        current = current->next;
        //++i;
    }
    return NULL;
}

void free(void* ptr) {
    if (ptr == NULL)
        return;

    block_t* block = blockHeader(ptr);

    block->used = false;

    // If block next to it is free, merge them
    if (block->next != NULL && block->next->used == false)
    {
        block->block_count = block->block_count + block->next->block_count;
        block->next = block->next->next;

        if (block->next != NULL)
            block->next->prev = block;
    }
}