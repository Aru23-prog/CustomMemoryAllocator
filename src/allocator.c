
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

#include "allocator.h"

// ==========================================
// 1. BLOCK METADATA
// ==========================================

typedef union Block Block;

union Block {
    struct {
        size_t size;
        size_t requested_size;
        int is_free;
        Block *next;
    } meta;

    max_align_t alignment;
};

// ==========================================
// 2. MEMORY ALIGNMENT
// ==========================================

#define ALIGNMENT 16

#define BLOCK_HEADER_SIZE \
    (((sizeof(Block) + ALIGNMENT - 1) / ALIGNMENT) * ALIGNMENT)

static size_t align_size(size_t size) {

    if (size > SIZE_MAX - (ALIGNMENT - 1)) {
        return 0;
    }

    return (size + ALIGNMENT - 1)
           & ~(ALIGNMENT - 1);
}

// ==========================================
// 3. MEMORY POOL
// ==========================================

typedef union {
    max_align_t alignment;
    unsigned char bytes[POOL_SIZE];
} MemoryPool;

static MemoryPool memory_pool;

static Block *head = NULL;
static int initialized = 0;

static AllocationStrategy strategy = FIRST_FIT;

// ==========================================
// 4. BLOCK ADDRESS HELPERS
// ==========================================

static void *block_payload(Block *block) {

    return (void *)((unsigned char *)block +
                    BLOCK_HEADER_SIZE);
}

static Block *payload_block(void *ptr) {

    return (Block *)((unsigned char *)ptr -
                     BLOCK_HEADER_SIZE);
}

// ==========================================
// 5. INITIALIZE MEMORY POOL
// ==========================================

void allocator_init(void) {

    if (initialized) {
        return;
    }

    head = (Block *)memory_pool.bytes;

    head->meta.size = POOL_SIZE - BLOCK_HEADER_SIZE;
    head->meta.requested_size = 0;
    head->meta.is_free = 1;
    head->meta.next = NULL;

    initialized = 1;
    
}

// ==========================================
// 6. ALLOCATION STRATEGY
// ==========================================

void set_allocation_strategy(AllocationStrategy new_strategy) {

    if (new_strategy == FIRST_FIT ||
        new_strategy == BEST_FIT) {

        strategy = new_strategy;
    }
}

// ==========================================
// 7. FIRST FIT / BEST FIT ALLOCATION
// ==========================================

void *my_malloc(size_t size) {

    if (!initialized) {
        allocator_init();
    }

    if (size == 0) {
        return NULL;
    }

    size_t requested = size;
    size_t aligned = align_size(size);

    if (aligned == 0) {
        return NULL;
    }

    Block *current = head;
    Block *chosen = NULL;

    while (current != NULL) {

        if (current->meta.is_free &&
            current->meta.size >= aligned) {

            if (strategy == FIRST_FIT) {
                chosen = current;
                break;
            }

            if (strategy == BEST_FIT &&
                (chosen == NULL ||
                 current->meta.size < chosen->meta.size)) {

                chosen = current;
            }
        }

        current = current->meta.next;
    }

    if (chosen == NULL) {
        return NULL;
    }

    // Split block if enough space remains
    size_t remaining = chosen->meta.size - aligned;

    if (remaining >= BLOCK_HEADER_SIZE + ALIGNMENT) {

        Block *new_block = (Block *)
            ((unsigned char *)block_payload(chosen) + aligned);

        new_block->meta.size =
            remaining - BLOCK_HEADER_SIZE;

        new_block->meta.requested_size = 0;
        new_block->meta.is_free = 1;
        new_block->meta.next = chosen->meta.next;

        chosen->meta.next = new_block;
        chosen->meta.size = aligned;
    }

    chosen->meta.is_free = 0;
    chosen->meta.requested_size = requested;

    return block_payload(chosen);
}

// ==========================================
// 8. COALESCE ADJACENT FREE BLOCKS
// ==========================================

void coalesce(void) {

    Block *current = head;

    while (current != NULL &&
           current->meta.next != NULL) {

        Block *next_block = current->meta.next;

        if (current->meta.is_free &&
            next_block->meta.is_free) {

            current->meta.size +=
                BLOCK_HEADER_SIZE +
                next_block->meta.size;

            current->meta.next =
                next_block->meta.next;
        }
        else {
            current = current->meta.next;
        }
    }
}

// ==========================================
// 9. FREE MEMORY
// ==========================================

void my_free(void *ptr) {

    if (ptr == NULL || !initialized) {
        return;
    }

    // Search for exact payload pointer.
    // Avoid dereferencing arbitrary user pointers.
    Block *current = head;

    while (current != NULL) {

        if (block_payload(current) == ptr) {
            break;
        }

        current = current->meta.next;
    }

    if (current == NULL || current->meta.is_free) {
        return;
    }

    current->meta.is_free = 1;
    current->meta.requested_size = 0;

    coalesce();
}

// ==========================================
// 10. CALLOC
// ==========================================

void *my_calloc(size_t count, size_t size) {

    if (size != 0 && count > SIZE_MAX / size) {
        return NULL;
    }

    size_t total = count * size;

    if (total == 0) {
        return NULL;
    }

    void *ptr = my_malloc(total);

    if (ptr != NULL) {
        memset(ptr, 0, total);
    }

    return ptr;
}

// ==========================================
// 11. REALLOC
// ==========================================

void *my_realloc(void *ptr, size_t new_size) {

    if (ptr == NULL) {
        return my_malloc(new_size);
    }

    if (new_size == 0) {
        my_free(ptr);
        return NULL;
    }

    size_t aligned = align_size(new_size);

    if (aligned == 0) {
        return NULL;
    }

    // Locate existing block
    Block *current = head;

    while (current != NULL &&
           block_payload(current) != ptr) {

        current = current->meta.next;
    }

    if (current == NULL || current->meta.is_free) {
        return NULL;
    }

    size_t old_size = current->meta.requested_size;

    // CASE 1: Existing capacity is sufficient
    if (current->meta.size >= aligned) {

        size_t remaining = current->meta.size - aligned;

        current->meta.requested_size = new_size;

        if (remaining >= BLOCK_HEADER_SIZE + ALIGNMENT) {

            Block *new_block = (Block *)
                ((unsigned char *)block_payload(current) +
                 aligned);

            new_block->meta.size =
                remaining - BLOCK_HEADER_SIZE;

            new_block->meta.requested_size = 0;
            new_block->meta.is_free = 1;
            new_block->meta.next = current->meta.next;

            current->meta.next = new_block;
            current->meta.size = aligned;

            coalesce();
        }

        return ptr;
    }

    // CASE 2: Expand into next free block
    Block *next = current->meta.next;

    if (next != NULL && next->meta.is_free) {

        size_t combined =
            current->meta.size +
            BLOCK_HEADER_SIZE +
            next->meta.size;

        if (combined >= aligned) {

            current->meta.size = combined;
            current->meta.next = next->meta.next;

            size_t remaining = combined - aligned;

            if (remaining >= BLOCK_HEADER_SIZE + ALIGNMENT) {

                Block *new_block = (Block *)
                    ((unsigned char *)block_payload(current) +
                     aligned);

                new_block->meta.size =
                    remaining - BLOCK_HEADER_SIZE;

                new_block->meta.requested_size = 0;
                new_block->meta.is_free = 1;
                new_block->meta.next = current->meta.next;

                current->meta.next = new_block;
                current->meta.size = aligned;
            }

            current->meta.requested_size = new_size;

            return ptr;
        }
    }

    // CASE 3: Allocate elsewhere and copy
    void *new_ptr = my_malloc(new_size);

    if (new_ptr == NULL) {
        return NULL;
    }

    size_t copy_size =
        old_size < new_size ? old_size : new_size;

    memcpy(new_ptr, ptr, copy_size);

    my_free(ptr);

    return new_ptr;
}

// ==========================================
// 12. MEMORY STATISTICS
// ==========================================

void get_memory_stats(MemoryStats *stats) {

    if (stats == NULL) {
        return;
    }

    *stats = (MemoryStats){0};

    if (!initialized) {
        return;
    }

    stats->total_pool = POOL_SIZE - BLOCK_HEADER_SIZE;

    Block *current = head;

    while (current != NULL) {

        stats->total_blocks++;

        if (current->meta.is_free) {

            stats->free_blocks++;

            stats->free_memory += current->meta.size;

            if (current->meta.size >
                stats->largest_free_block) {

                stats->largest_free_block =
                    current->meta.size;
            }
        }
        else {

            stats->allocated_blocks++;

            stats->allocated_memory +=
                current->meta.size;

            stats->internal_fragmentation +=
                current->meta.size -
                current->meta.requested_size;
        }

        current = current->meta.next;
    }

    if (stats->free_memory > 0) {

        stats->external_fragmentation =
            1.0 -
            ((double)stats->largest_free_block /
             stats->free_memory);
    }
}
