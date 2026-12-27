
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "allocator.h"

#define ITERATIONS 2000

static void print_stats(const MemoryStats *stats)
{
    printf("\n===== FRAGMENTATION ANALYSIS =====\n");

    printf("Total blocks          : %zu\n", stats->total_blocks);
    printf("Allocated blocks      : %zu\n", stats->allocated_blocks);
    printf("Free blocks           : %zu\n", stats->free_blocks);
    printf("Allocated memory      : %zu bytes\n", stats->allocated_memory);
    printf("Free memory           : %zu bytes\n", stats->free_memory);
    printf("Largest free block    : %zu bytes\n", stats->largest_free_block);
    printf("Internal fragmentation: %zu bytes\n",
           stats->internal_fragmentation);

    printf("External fragmentation: %.2f%%\n",
           stats->external_fragmentation * 100.0);
}

static int run_benchmark(AllocationStrategy strategy)
{
    const size_t initial_sizes[8] = {
        128, 256, 96, 320, 160, 224, 112, 288
    };

    const size_t replacement_sizes[4] = {
        80, 64, 128, 96
    };

    void *blocks[12] = { NULL };

    set_allocation_strategy(strategy);

    clock_t start = clock();

    MemoryStats fragmentation_sample = {0};

    for (int iteration = 0; iteration < ITERATIONS; iteration++)
    {
        // Step 1: Allocate eight blocks.
        for (int i = 0; i < 8; i++)
        {
            blocks[i] = my_malloc(initial_sizes[i]);

            if (blocks[i] == NULL)
            {
                printf("Initial allocation failed.\n");
                goto cleanup;
            }
        }

        // Step 2: Free alternating blocks to create gaps.
        for (int i = 0; i < 8; i += 2)
        {
            my_free(blocks[i]);
            blocks[i] = NULL;
        }

        // Step 3: Allocate smaller blocks into the available gaps.
        for (int i = 0; i < 4; i++)
        {
            blocks[i + 8] = my_malloc(replacement_sizes[i]);

            if (blocks[i + 8] == NULL)
            {
                printf("Replacement allocation failed.\n");
                goto cleanup;
            }
        }

        // Save fragmentation statistics from the first iteration.
        if (iteration == 0)
        {
            get_memory_stats(&fragmentation_sample);
        }

        // Step 4: Free everything before the next iteration.
        for (int i = 0; i < 12; i++)
        {
            if (blocks[i] != NULL)
            {
                my_free(blocks[i]);
                blocks[i] = NULL;
            }
        }
    }

    {
        clock_t end = clock();

        double elapsed_ms =
            1000.0 * (double)(end - start) / CLOCKS_PER_SEC;

        printf("\n=================================\n");
        printf("       ALLOCATOR BENCHMARK\n");
        printf("=================================\n");

        printf("Strategy       : %s\n",
               strategy == FIRST_FIT ? "First Fit" : "Best Fit");

        printf("Iterations     : %d\n", ITERATIONS);
        printf("Elapsed time   : %.3f ms\n", elapsed_ms);

        printf("Average/round  : %.6f ms\n",
               elapsed_ms / ITERATIONS);

        print_stats(&fragmentation_sample);
    }

    return 0;

cleanup:
    for (int i = 0; i < 12; i++)
    {
        if (blocks[i] != NULL)
        {
            my_free(blocks[i]);
            blocks[i] = NULL;
        }
    }

    return 1;
}

int main(int argc, char *argv[])
{
    if (argc != 2 ||
        (strcmp(argv[1], "first") != 0 &&
         strcmp(argv[1], "best") != 0))
    {
        printf("Usage: benchmark.exe first\n");
        printf("   or: benchmark.exe best\n");
        return 1;
    }

    allocator_init();

    AllocationStrategy strategy =
        strcmp(argv[1], "first") == 0 ? FIRST_FIT : BEST_FIT;

    return run_benchmark(strategy);
}
