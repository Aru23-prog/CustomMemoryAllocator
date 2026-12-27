
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "allocator.h"

#define SLOTS 100
#define OPERATIONS 1000

static void stress_test(AllocationStrategy strategy)
{
    void *slots[SLOTS] = { NULL };

    set_allocation_strategy(strategy);

    int successful_allocations = 0;
    int successful_frees = 0;

    for (int i = 0; i < OPERATIONS; i++)
    {
        int index = rand() % SLOTS;

        if (slots[index] == NULL)
        {
            size_t size = 1 + rand() % 200;

            slots[index] = my_malloc(size);

            if (slots[index] != NULL)
            {
                successful_allocations++;
            }
        }
        else
        {
            my_free(slots[index]);
            slots[index] = NULL;
            successful_frees++;
        }
    }

    // Release all remaining allocations.
    for (int i = 0; i < SLOTS; i++)
    {
        if (slots[i] != NULL)
        {
            my_free(slots[i]);
            slots[i] = NULL;
            successful_frees++;
        }
    }

    MemoryStats stats;
    get_memory_stats(&stats);

    printf("\nStrategy: %s\n",
           strategy == FIRST_FIT ? "First Fit" : "Best Fit");

    printf("Successful allocations: %d\n", successful_allocations);
    printf("Successful frees      : %d\n", successful_frees);
    printf("Remaining blocks      : %zu\n", stats.total_blocks);
    printf("Free blocks           : %zu\n", stats.free_blocks);
    printf("Allocated blocks      : %zu\n", stats.allocated_blocks);
    printf("Free memory           : %zu bytes\n", stats.free_memory);

    assert(stats.total_blocks == 1);
    assert(stats.free_blocks == 1);
    assert(stats.allocated_blocks == 0);

    puts("Stress test passed.");
}

int main(void)
{
    srand(42);

    allocator_init();

    stress_test(FIRST_FIT);
    stress_test(BEST_FIT);

    return 0;
}
