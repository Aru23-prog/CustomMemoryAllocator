#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>

#define POOL_SIZE 4096u

typedef enum {
    FIRST_FIT,
    BEST_FIT
} AllocationStrategy;

typedef struct {
    size_t total_pool;              /* Pool bytes available after the first header */
    size_t allocated_memory;        /* Allocated block capacity, excluding headers */
    size_t free_memory;             /* Free block capacity, excluding headers */
    size_t largest_free_block;
    size_t total_blocks;
    size_t allocated_blocks;
    size_t free_blocks;
    size_t internal_fragmentation;  /* Capacity minus requested bytes */
    double external_fragmentation;  /* 0.0 to 1.0 */
} MemoryStats;

/* Initialize the fixed memory pool. Safe to call more than once. */
void allocator_init(void);

/* Select the policy used by subsequent allocations. */
void set_allocation_strategy(AllocationStrategy strategy);

/* Allocate, release, zero-initialize, or resize memory in the pool. */
void *my_malloc(size_t size);
void my_free(void *ptr);
void *my_calloc(size_t count, size_t size);
void *my_realloc(void *ptr, size_t new_size);

/* Collect allocator statistics. */
void get_memory_stats(MemoryStats *stats);

#endif
