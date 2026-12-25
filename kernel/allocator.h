#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>

#include <stdint.h>


typedef struct {
    uint8_t *buffer;
    size_t capacity;
    size_t offset;
} bump_allocator;

void bump_init(bump_allocator* arena, void* backing_buffer, size_t cap);
int install_bump(void);

extern bump_allocator arena;

void* bump(bump_allocator* arena, size_t bytes);
void bump_reset(bump_allocator* arena);
void OOM_handler(void);

#define HEAP_SIZE  2000
#define BLOCK_SIZE 16

typedef struct block {
    uint32_t magic;
    bool used;
    size_t block_count;
    struct block* next;
    struct block* prev;
} block_t;

static block_t* cheap = NULL;

int heap_init(void);
block_t* findRemainder(block_t *block_whole, size_t blocks_needed);
void* blockData(block_t* block);
block_t* blockHeader(void* data);
void* malloc(size_t data_bytes);
void free(void* ptr);

#endif // ALLOCATOR