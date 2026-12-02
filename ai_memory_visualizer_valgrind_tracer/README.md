# AI Memory Visualizer + Valgrind Tracer

## Project Overview

This project demonstrates how memory works in C and how memory-related errors can be detected and analyzed using Valgrind.

It includes four C programs that demonstrate stack memory, heap allocation, pointer aliasing, memory leaks, use-after-free, and NULL pointer dereferencing.

## Project Structure

```text
ai_memory_visualizer_valgrind_tracer/
├── README.md
├── programs/
│   ├── Makefile
│   ├── stack_example.c
│   ├── heap_example.c
│   ├── aliasing_example.c
│   └── crash_example.c
└── analysis/
    ├── memory_maps.md
    ├── valgrind_analysis.md
    └── crash_report.md
```

## Programs

| Program | Purpose |
|---|---|
| `stack_example` | Demonstrates stack memory, local variables, and function calls. |
| `heap_example` | Demonstrates dynamic memory allocation and memory ownership. |
| `aliasing_example` | Demonstrates two pointers referencing the same allocation and a use-after-free error. |
| `crash_example` | Demonstrates a NULL pointer dereference that causes a segmentation fault. |

## Build

Navigate to the programs directory and compile the programs:

```bash
cd programs
make
```

The Makefile uses GCC with warning flags and debug symbols (`-g`).

## Run

Run each program separately:

```bash
./stack_example
./heap_example
./aliasing_example
./crash_example
```

**Note:** `crash_example` is expected to terminate with a segmentation fault because it deliberately attempts to write through a NULL pointer.

## Valgrind Analysis

Run Valgrind on each program:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./stack_example
valgrind --leak-check=full --show-leak-kinds=all ./heap_example
valgrind --leak-check=full --show-leak-kinds=all ./aliasing_example
valgrind --leak-check=full --show-leak-kinds=all ./crash_example
```

Valgrind helps identify invalid memory accesses, use-after-free errors, and memory leaks.

## Analysis Documentation

The `analysis/` directory contains the project reports:

- **memory_maps.md:** Explains memory layout, stack and heap behavior, and pointer relationships.
- **valgrind_analysis.md:** Documents Valgrind findings and connects detected errors to the source code.
- **crash_report.md:** Explains the crash in `crash_example`, its root cause, and the sequence of events leading to the segmentation fault.

## Learning Objectives

By completing this project, the goal is to understand:

- The difference between stack and heap memory.
- Memory allocation and deallocation using `malloc` and `free`.
- Pointer aliasing and dangling pointers.
- Memory leaks and invalid memory access.
- How to interpret Valgrind reports.
- How to analyze crashes and evaluate AI-generated explanations critically.
