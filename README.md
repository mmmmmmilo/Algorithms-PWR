# Algorithms and Complexity: University Projects

A professional collection of university coursework implementations focusing on algorithmic efficiency, complexity analysis, and advanced data structures. This repository serves as a unified workspace for multiple distinct, high-performance applications written in modern **C++17**, evaluating fundamental computer science problems across sorting and graph theory domains.

---

## Repository Overview

This repository acts as a centralized suite containing two standalone C++ projects. Each project is designed to evaluate theoretical algorithm complexity bounds against actual, empirical CPU execution times. Both applications feature interactive command-line interfaces (CLIs), dynamic input generation, and high-precision benchmarking statistics.

### Projects included in this repository:
1. **Project 1 (P1) - Sorting Algorithms Performance Benchmark**: Benchmarks insertion sort, heap sort, shell sort, and quick sort across various array sizes and initial sorting configurations.
2. **Project 2 (P2) - Graph Algorithms Suite**: Compares graph representations (Adjacency Lists vs. Adjacency Matrices) and evaluates fundamental graph problems: Minimum Spanning Trees (MST), Single Source Shortest Paths (SSSP), and Maximum Flow (Max Flow).

---

## Project 1: Sorting Algorithms Performance Benchmark (P1)

### Description
Project 1 is a comprehensive sorting utility designed to analyze the empirical execution time of classic sorting algorithms. Sorting performance varies heavily depending on the size and initial sorted state of an array. To test this, P1 offers options to automatically generate random, sorted, reverse-sorted, or partially sorted arrays, or to read customized data from physical files. It measures performance with microsecond-level precision using C++ high-resolution timers.

### Implemented Sorting Algorithms
*   **Insertion Sort**: An $O(n^2)$ comparison sorting algorithm, serving as an empirical baseline for small and mostly-sorted arrays.
*   **Heap Sort**: An $O(n \log n)$ binary heap-based sort, providing stable performance and guaranteeing optimal worst-case complexity.
*   **Shell Sort**: A generalization of insertion sort that uses customizable gap sequences. This project implements:
    *   **Hibbard's Gap Sequence** ($2^k - 1$)
    *   **Sedgewick's Gap Sequence** (interleaved formulas matching $9 \cdot 4^i - 9 \cdot 2^i + 1$ and $4^i - 3 \cdot 2^i + 1$)
*   **Quick Sort**: A highly efficient divide-and-conquer sorting algorithm. To analyze optimization strategies, P1 implements four pivot selection methods:
    1.  **Left-most element** (vulnerable to sorted inputs)
    2.  **Right-most element**
    3.  **Middle element**
    4.  **Randomly chosen element** (resilient against sorted inputs)

### Key Features
*   **Highly Flexible Generation**: Generates array elements within a default range of `[-65536, 65536]` supporting both standard `int` and `double` data types.
*   **Five Initial Sorting Configurations**:
    1.  **Random Order**: Uniform distribution of integers or floats.
    2.  **Fully Sorted (Ascending)**: Pre-sorted in ascending order.
    3.  **Fully Sorted (Descending)**: Pre-sorted in descending order (reverse-sorted).
    4.  **Partially Sorted (33%)**: Pre-sorts the first 33% of the array elements.
    5.  **Partially Sorted (66%)**: Pre-sorts the first 66% of the array elements.
*   **Dual Operation Modes**:
    *   **Single Array Mode**: Load or generate a single array, run a chosen algorithm, print intermediate steps, and display execution logs.
    *   **Multiple Array Mode**: Benchmark sorting algorithms on up to 1,000 generated arrays to gather high-fidelity average performance metrics.

### Used Technologies
*   **Language**: C++17
*   **Build System**: CMake (minimum version 3.27)
*   **Libraries**: Standard Template Library (STL) including `<random>`, `<chrono>`, and `<fstream>`

### Input File Format (P1)
For manual array parsing, P1 reads plain text files formatted as follows:
```text
<number_of_elements>
<element_1> <element_2> <element_3> ... <element_N>
```
*Example:*
```text
5
45 -12 783 0 92
```

### Compilation and Run Instructions
To build and execute Project 1, run the following commands in your shell:

#### Linux
```bash
# Navigate to Project 1 directory
cd P1

# Create and enter the build directory
mkdir -p build && cd build

# Configure and compile in Release mode
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build .

# Run the executable
./P1
```

#### Windows (Command Prompt / PowerShell)
```cmd
:: Navigate to Project 1 directory
cd P1

:: Create and enter build folder
mkdir build
cd build

:: Generate build files and compile
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . --config Release

:: Run the executable
.\Release\P1.exe
```

---

## Project 2: Graph Theory Algorithms Suite (P2)

### Description
Project 2 is an advanced benchmarking platform dedicated to assessing the efficiency of fundamental graph algorithms. Memory representations greatly impact the efficiency of graph traversals and edge relaxations. P2 implements, prints, and visualizes graphs in both **Adjacency Lists** and **Adjacency Matrices**, then runs comparative benchmarks across three central graph problem classes: Minimal Spanning Trees, Single Source Shortest Paths, and Max Flow.

### Problem Classes & Implemented Algorithms
1.  **Minimal Spanning Tree (MST)** (Undirected Graphs)
    *   **Prim's Algorithm**: Utilizes a binary min-priority queue on Adjacency Lists ($O(E \log V)$) and an array-based minimum weight sweep on Adjacency Matrices ($O(V^2)$).
    *   **Kruskal's Algorithm**: Leverages a highly optimized **Disjoint Set Union (DSU)** structure with path compression and rank-based union to achieve nearly $O(E \log V)$ performance.
2.  **Single Source Shortest Path (SSSP)** (Directed Graphs)
    *   **Dijkstra's Algorithm**: Solves shortest paths on non-negative edge weight graphs.
    *   **Bellman-Ford Algorithm**: Solves shortest paths on graphs with arbitrary weights, including robust detection of negative-weight cycles.
3.  **Maximum Flow (Max Flow)** (Directed Capacity Networks)
    *   **Ford-Fulkerson Algorithm**:
        *   **Edmonds-Karp variant**: Utilizes Breadth-First Search (BFS) for locating augmenting paths, guaranteeing termination in $O(V E^2)$ time.
        *   **DFS-based variant**: Employs Depth-First Search (DFS) for augmenting path discovery.

### Key Features
*   **Dual Representation Engine**:
    *   **Adjacency List ($O(V + E)$ space)**: Tailored for sparse graphs; provides rapid adjacency iteration.
    *   **Adjacency Matrix ($O(V^2)$ space)**: Perfect for dense graphs; delivers constant-time $O(1)$ edge existence lookups.
*   **Custom Graph Generator**:
    *   Generates up to 100 random graphs.
    *   Supports vertex counts ($V$) ranging from $2$ to $4000$.
    *   Computes minimum mathematical density bounds to guarantee connectivity.
    *   Distributes random weights within customizable bounds.
*   **Extensive File Loading**: Reads graph data from simple text formats, adjusting the configuration parameters based on the chosen problem class.

### Used Technologies
*   **Language**: C++17
*   **Build System**: CMake (minimum version 3.27)
*   **Libraries**: STL vectors, queues, stacks, and `chrono` timing tools.

### Input File Format (P2)
Graph files contain edge definitions and starting parameters. The required format varies based on the target menu:

#### 1. Minimal Spanning Tree (MST) Mode
```text
<number_of_edges> <number_of_vertices>
<source_1> <destination_1> <weight_1>
<source_2> <destination_2> <weight_2>
...
```

#### 2. Single Source Shortest Path (SSSP) Mode
```text
<number_of_edges> <number_of_vertices> <start_vertex>
<source_1> <destination_1> <weight_1>
...
```

#### 3. Maximum Flow (Max Flow) Mode
```text
<number_of_edges> <number_of_vertices> <start_vertex> <sink_vertex>
<source_1> <destination_1> <capacity_1>
...
```

*Example for SSSP Mode:*
```text
4 3 0
0 1 10
0 2 15
1 2 2
2 1 5
```

### Compilation and Run Instructions

#### Linux
```bash
# Navigate to Project 2 directory
cd P2

# Create and enter the build directory
mkdir -p build && cd build

# Configure and compile in Release mode
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build .

# Run the executable
./P2
```

#### Windows (Command Prompt / PowerShell)
```cmd
:: Navigate to Project 2 directory
cd P2

:: Create and enter build folder
mkdir build
cd build

:: Generate build files and compile
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . --config Release

:: Run the executable
.\Release\P2.exe
```

---

## Technical Performance Notes
*   **Time Resolution**: Both projects leverage `<chrono>`'s high-resolution clock, which maps to hardware counters providing sub-microsecond timing accuracy.
*   **Memory Efficiency**: Graph matrices utilize 2D dynamic pointers (`int**`), allocated and deallocated sequentially to ensure zero memory leaks. Adjacency lists leverage efficient contiguous elements in `std::vector` pairings to maximize CPU cache locality during algorithm traversals.
*   **Stack Bounds**: The recursive implementations (such as DFS and randomized Quick Sort) require a deep stack when handling large arrays or very large vertices. It is highly recommended to compile with the provided CMake scripts, which automatically expand the stack to 16 MB.
