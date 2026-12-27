#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdalign.h>

#include "allocator.h"

static void test_basic_allocation_and_free(void)
{
    
    void *a = my_malloc(100);
    void *b = my_malloc(200);
    printf("Alignment requirement: %zu\n",
       (size_t)_Alignof(max_align_t));

    printf("Pointer A: %p\n", a);

    printf("Pointer A modulo alignment: %zu\n",
       (size_t)((uintptr_t)a % _Alignof(max_align_t)));
    assert(a != NULL && b != NULL);
    assert((uintptr_t)a % _Alignof(max_align_t) == 0);
    assert((uintptr_t)b % _Alignof(max_align_t) == 0);

    my_free(a);
    my_free(b);

    MemoryStats stats;
    get_memory_stats(&stats);
    assert(stats.total_blocks == 1);
    assert(stats.free_blocks == 1);
    assert(stats.allocated_blocks == 0);
}

static void test_calloc(void)
{
    int *values = my_calloc(8, sizeof(*values));
    assert(values != NULL);
    for (size_t i = 0; i < 8; ++i) {
        assert(values[i] == 0);
    }
    my_free(values);

    assert(my_calloc(SIZE_MAX, 2) == NULL);
}

static void test_realloc_preserves_data(void)
{
    int *values = my_malloc(3 * sizeof(*values));
    assert(values != NULL);
    values[0] = 11;
    values[1] = 22;
    values[2] = 33;

    int *larger = my_realloc(values, 12 * sizeof(*values));
    assert(larger != NULL);
    assert(larger[0] == 11);
    assert(larger[1] == 22);
    assert(larger[2] == 33);

    int *smaller = my_realloc(larger, 2 * sizeof(*larger));
    assert(smaller != NULL);
    assert(smaller[0] == 11 && smaller[1] == 22);
    my_free(smaller);
}

static void test_null_and_double_free(void)
{
    my_free(NULL);
    void *ptr = my_malloc(64);
    assert(ptr != NULL);
    my_free(ptr);
    my_free(ptr); /* Must be ignored by this allocator. */
}

static void test_allocation_strategies(void)
{
    set_allocation_strategy(FIRST_FIT);
    void *a = my_malloc(128);
    void *b = my_malloc(256);
    assert(a != NULL && b != NULL);
    my_free(a);
    my_free(b);

    set_allocation_strategy(BEST_FIT);
    void *c = my_malloc(100);
    assert(c != NULL);
    my_free(c);
    set_allocation_strategy(FIRST_FIT);
}

int main(void)
{
    allocator_init();

    test_basic_allocation_and_free();
    test_calloc();
    test_realloc_preserves_data();
    test_null_and_double_free();
    test_allocation_strategies();

    MemoryStats stats;
    get_memory_stats(&stats);
    assert(stats.total_blocks == 1);
    assert(stats.free_blocks == 1);
    assert(stats.allocated_blocks == 0);

    puts("All allocator tests passed.");
    return 0;
}
