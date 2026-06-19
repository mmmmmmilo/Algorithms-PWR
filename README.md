# Algorithms and Complexity: University Projects

A small collection of university coursework implementations focusing on algorithmic efficiency, complexity analysis, and advanced data structures. This repository serves as a unified workspace for multiple distinct, high-performance applications written in modern **C++17**, evaluating fundamental computer science problems across sorting and graph theory domains.

## Repository Overview

This repository acts as a centralized suite containing two standalone C++ projects. Each project is designed to evaluate theoretical algorithm complexity bounds against actual, empirical CPU execution times. Both applications feature interactive command-line interfaces (CLIs), dynamic input generation, and high-precision benchmarking statistics.

### Projects included in this repository:
1. **Project 1 (P1) - Sorting Algorithms Performance Benchmark:** Benchmarks insertion sort, heap sort, shell sort, and quick sort across various array sizes and initial sorting configurations.
2. **Project 2 (P2) - Graph Algorithms Suite:** Compares graph representations (Adjacency Lists vs. Adjacency Matrices) and evaluates fundamental graph problems: Minimum Spanning Trees (MST), Single Source Shortest Paths (SSSP), and Maximum Flow (Max Flow).

---

## Project 1: Sorting Algorithms Performance Benchmark (P1)

### Description
Project 1 is a comprehensive sorting utility designed to analyze the execution time of classic sorting algorithms. Sorting performance varies heavily depending on the size and initial sorted state of an array. To test this, P1 offers options to automatically generate random, sorted, reverse-sorted, or partially sorted arrays, or to read customized data from physical files. It measures performance with microsecond-level precision using C++ high-resolution timers.

### Implemented Sorting Algorithms
* **Insertion Sort:** An $O(n^2)$ comparison sorting algorithm, serving as an empirical baseline for small and mostly-sorted arrays.
* **Heap Sort:** An $O(n \log n)$ binary heap-based sort, providing stable performance and guaranteeing optimal worst-case complexity.
* **Shell Sort:** A generalization of insertion sort using customizable gap sequences:
  * **Hibbard's Gap Sequence** ($2^k - 1$)
  * **Sedgewick's Gap Sequence** (interleaved formulas matching $9 \cdot 4^i - 9 \cdot 2^i + 1$ and $4^i - 3 \cdot 2^i + 1$)
* **Quick Sort:** A highly efficient divide-and-conquer algorithm implementing four pivot selection methods (Left-most, Right-most, Middle, and Randomly chosen) to analyze optimization strategies against pre-sorted inputs.

### Input File Format (P1)
For manual array parsing, P1 reads plain text files formatted as follows:
```text
<number_of_elements>
<element_1> <element_2> <element_3> ... <element_N>

```

---

## Project 2: Graph Theory Algorithms Suite (P2)

### Description

Project 2 is an advanced benchmarking platform dedicated to assessing the efficiency of fundamental graph algorithms. Memory representations greatly impact the efficiency of graph traversals and edge relaxations. P2 implements, prints, and visualizes graphs in both **Adjacency Lists** and **Adjacency Matrices**, then runs comparative benchmarks across three central graph problem classes.

### Problem Classes & Implemented Algorithms

1. **Minimal Spanning Tree (MST)** (Undirected Graphs)
* **Prim's Algorithm:** Utilizes a binary min-priority queue on Adjacency Lists ($O(E \log V)$) and an array-based minimum weight sweep on Adjacency Matrices ($O(V^2)$).
* **Kruskal's Algorithm:** Leverages a highly optimized **Disjoint Set Union (DSU)** structure with path compression and rank-based union to achieve nearly $O(E \log V)$ performance.


2. **Single Source Shortest Path (SSSP)** (Directed Graphs)
* **Dijkstra's Algorithm:** Solves shortest paths on non-negative edge weight graphs.
* **Bellman-Ford Algorithm:** Solves shortest paths on graphs with arbitrary weights, including detection of negative-weight cycles.


3. **Maximum Flow (Max Flow)** (Directed Capacity Networks)
* **Ford-Fulkerson Algorithm:** Implemented with both the **Edmonds-Karp variant** (BFS for augmenting paths, $O(V E^2)$) and a DFS-based variant.



### Input File Format (P2)

Graph files contain edge definitions and starting parameters. Example for SSSP Mode:

```text
<number_of_edges> <number_of_vertices> <start_vertex>
<source_1> <destination_1> <weight_1>
...

```

---

## Technical Performance Notes

* **Time Resolution:** Both projects leverage `<chrono>`'s high-resolution clock, which maps to hardware counters providing sub-microsecond timing accuracy.
* **Memory Efficiency:** Graph matrices utilize 2D dynamic pointers (`int`), allocated and deallocated sequentially to ensure zero memory leaks. Adjacency lists leverage contiguous elements in `std::vector` pairings to maximize CPU cache locality during algorithm traversals.
* **Stack Bounds:** The recursive implementations (such as DFS and randomized Quick Sort) require a deep stack when handling large arrays or very large vertices.
* **On Windows:** The provided CMake configuration automatically explicitly expands the linker stack reserve to 16 MB.
* **On Linux:** The stack size is OS-managed. It is highly recommended to manually increase the stack limit before execution using the terminal command: `ulimit -s 16384`.



---

## Compilation & Build Instructions

### Prerequisites

Ensure the following tools are installed and accessible in your system's `PATH`:

* **C++ Compiler:** MSVC (Windows), GCC 7+, or Clang 5+ (Linux) with C++17 support.
* **CMake:** Version 3.27 or newer.

### Linux

Generate build files and compile:

```bash
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build .

```

### Windows

Ensure you have your compiler environment correctly configured.

Generate build files and compile:

```cmd
mkdir build
cd build
cmake ..
cmake --build . --config Release

```

### Running the Applications

Both executables are generated in the build directory. Run them directly from there based on the project you want to test:

#### Project 1 (Sorting Benchmark)

* **Linux:** `./P1`
* **Windows:** `.\Release\P1.exe`

#### Project 2 (Graph Suite)

* **Linux:** `./P2`
* **Windows:** `.\Release\P2.exe`
