#include <stdio.h>
#include "allocator.h"

static void display_stats(void)
{
    MemoryStats stats;
    get_memory_stats(&stats);

    printf("\n===== MEMORY STATISTICS =====\n");
    printf("Pool payload capacity : %zu bytes\n", stats.total_pool);
    printf("Allocated capacity    : %zu bytes\n", stats.allocated_memory);
    printf("Free capacity         : %zu bytes\n", stats.free_memory);
    printf("Largest free block    : %zu bytes\n", stats.largest_free_block);
    printf("Total blocks          : %zu\n", stats.total_blocks);
    printf("Allocated blocks      : %zu\n", stats.allocated_blocks);
    printf("Free blocks           : %zu\n", stats.free_blocks);
    printf("Internal fragmentation: %zu bytes\n", stats.internal_fragmentation);
    printf("External fragmentation: %.2f%%\n", stats.external_fragmentation * 100.0);
}

int main(void)
{
    allocator_init();
    printf("CUSTOM MEMORY ALLOCATOR DEMO\n");

    int *numbers = my_malloc(5 * sizeof(*numbers));
    if (numbers == NULL) {
        fprintf(stderr, "Initial allocation failed.\n");
        return 1;
    }

    for (int i = 0; i < 5; ++i) {
        numbers[i] = (i + 1) * 10;
    }

    printf("\nInitial allocation: ");
    for (int i = 0; i < 5; ++i) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    int *resized = my_realloc(numbers, 10 * sizeof(*numbers));
    if (resized == NULL) {
        fprintf(stderr, "Reallocation failed; original allocation is still valid.\n");
        my_free(numbers);
        return 1;
    }
    numbers = resized;

    for (int i = 5; i < 10; ++i) {
        numbers[i] = (i + 1) * 10;
    }

    printf("After realloc:       ");
    for (int i = 0; i < 10; ++i) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    int *zeros = my_calloc(5, sizeof(*zeros));
    if (zeros == NULL) {
        fprintf(stderr, "Calloc failed.\n");
        my_free(numbers);
        return 1;
    }

    printf("Calloc values:       ");
    for (int i = 0; i < 5; ++i) {
        printf("%d ", zeros[i]);
    }
    printf("\n");

    set_allocation_strategy(BEST_FIT);
    printf("\nAllocation strategy: Best Fit\n");
    display_stats();

    my_free(numbers);
    my_free(zeros);

    printf("\nAfter freeing both allocations:");
    display_stats();

    return 0;
}
