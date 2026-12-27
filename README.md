# Custom Memory Allocator in C

A fixed-size memory allocator implemented in C that demonstrates how dynamic memory allocation works internally. The project implements allocation strategies, memory block management, fragmentation analysis, and performance benchmarking.

## Features

- Fixed-size 4096-byte memory pool.
- First Fit and Best Fit allocation strategies.
- Block metadata management using a linked list.
- Memory block splitting during allocation.
- Coalescing of adjacent free blocks.
- Custom implementations of `malloc`, `free`, `calloc`, and `realloc`.
- Internal and external fragmentation tracking.
- Allocation benchmarks and stress testing.

## Project Structure

```text
CustomMemoryAllocator/
├── include/
│   └── allocator.h
├── src/
│   ├── allocator.c
│   ├── main.c
│   └── benchmark.c
├── tests/
│   ├── test_allocator.c
│   └── stress_test.c
├── results/
│   ├── execution_time.png
│   ├── internal_fragmentation.png
│   └── external_fragmentation.png
├── visualize_results.py
└── README.md
```

## How It Works

The allocator manages a fixed-size memory pool divided into blocks. Each block contains metadata describing its capacity, requested size, allocation status, and pointer to the next block.

### Allocation Strategies

**First Fit:** Searches the linked list and selects the first free block large enough to satisfy the request.

**Best Fit:** Searches the available free blocks and selects the smallest block that can satisfy the request.

### Block Splitting

When a free block is larger than the requested allocation, it is split into an allocated block and a remaining free block, provided enough space remains for another block header and payload.

### Coalescing

When memory is released, adjacent free blocks are merged to reduce external fragmentation.

## Memory Fragmentation

**Internal fragmentation:** Memory wasted inside allocated blocks because the allocator rounds requests up to the required alignment.

**External fragmentation:** Free memory that is distributed across multiple non-contiguous blocks.

The allocator calculates external fragmentation using:

```text
1 - (Largest Free Block / Total Free Memory)
```

## Benchmark Results

A workload of 2,000 allocation cycles was used to compare First Fit and Best Fit.

| Metric | First Fit | Best Fit |
|---|---:|---:|
| Execution time | 2 ms | 12 ms |
| Internal fragmentation | 80 bytes | 16 bytes |
| External fragmentation | 0.71% | 2.11% |
| Total blocks | 10 | 11 |

These are results from one benchmark run and may vary across executions and environments.

### Observations

- First Fit was faster in the observed workload.
- Best Fit produced lower internal fragmentation.
- Best Fit had higher external fragmentation in this particular workload.
- Allocation strategy performance depends on allocation patterns and block distribution.

## Stress Testing

The allocator was tested with 1,000 random allocation/free operations per strategy.

| Metric | First Fit | Best Fit |
|---|---:|---:|
| Successful allocations | 346 | 344 |
| Successful frees | 346 | 344 |
| Remaining blocks | 1 | 1 |
| Remaining allocated blocks | 0 | 0 |

Both strategies successfully recovered the entire usable memory pool after all allocations were released.

## Building and Running

Compile the demonstration:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/allocator.c src/main.c -o allocator.exe
.\allocator.exe
```

Run unit tests:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/allocator.c tests/test_allocator.c -o test_allocator.exe
.\test_allocator.exe
```

Run benchmarks:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/allocator.c src/benchmark.c -o benchmark.exe

.\benchmark.exe first
.\benchmark.exe best
```

Run stress tests:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/allocator.c tests/stress_test.c -o stress_test.exe
.\stress_test.exe
```

Generate visualisations:

```powershell
python -m pip install matplotlib
python visualize_results.py
```

## Limitations

- Uses a fixed-size memory pool.
- Not thread-safe.
- Uses a linked list, so allocation searches are linear in the number of blocks.
- Does not implement advanced allocator techniques such as segregated free lists or buddy allocation.
- Benchmark results are workload- and environment-dependent.

## Future Improvements

- Implement segregated free lists.
- Add allocation tracking and leak detection.
- Compare against the standard C allocator.
- Add more realistic allocation workloads.
- Improve benchmark methodology using repeated trials and statistical summaries.

## Technologies

- C
- GCC
- Python
- Matplotlib
- PowerShell

## Learning Outcomes

This project explores memory management, pointer arithmetic, data structures, alignment, fragmentation, allocation strategies, and performance analysis.
