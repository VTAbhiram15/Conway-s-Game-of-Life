# Conway's Game of Life (Optimized C++ & SFML)

A high-performance, real-time interactive simulation of Conway's Game of Life built from scratch using C++ and the SFML graphics library.

## Key Features & Interactive Controls
- **Live Density Tuning:** Adjust initial cell spawn percentage dynamically using `J` (increase by 5%) and `K` (decrease by 5%).
- **Instant Regeneration:** Press `R` while paused to wipe the grid and generate a new random state at the current density.
- **Simulation Control:** Use the `Spacebar` to seamlessly toggle between real-time play and pause modes.

## Technical Architecture & Optimizations

Instead of a naive matrix implementation, this project utilizes systems-level optimizations to maintain a locked 60 FPS across large grids:

1. **Double Buffering & Pointer Swapping (`std::swap`):** To avoid altering the past while calculating cell states, the simulation reads from `grid` and writes to `nextGrid`. Instead of wasting CPU cycles copying data cell-by-cell at the end of a frame, it uses `std::swap(grid, nextGrid)` to swap memory pointers instantly.
2. **Loop Unrolling (Manual 8-Neighbor Lookup):** Replaced nested loops for spatial neighbor lookups with explicit sequential memory additions, eliminating loop-counter overhead and maximizing instruction-stream throughput for the CPU.
3. **Inner Safe-Zone Boundaries:** Configured the simulation matrix loops to bypass the absolute outer borders (`row 0` and `col 0`), creating a frozen dead-zone that entirely prevents out-of-bounds memory segmentation faults without requiring expensive runtime conditional checks.

## Prerequisites & Compilation

### Dependencies
- C++17 or higher
- SFML 2.5.1+

### Build via Terminal (g++)
```bash
g++ -c src/main.cpp -I/path/to/SFML/include
g++ main.o -o GameOfLife -L/path/to/SFML/lib -lsfml-graphics -lsfml-window -lsfml-system
./GameOfLife