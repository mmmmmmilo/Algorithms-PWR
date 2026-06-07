#pragma once
#include "Algorithms/InsertionSort.h"
#include "Algorithms/HeapSort.h"
#include "Algorithms/ShellSort.h"
#include "Algorithms/QuickSort.h"


class SortManager {
public:
    InsertionSort insertionSort;
    HeapSort heapSort;
    ShellSort shellSort;
    QuickSort quickSort;

    int sort_count = 0;
    double sort_time[8];

    SortManager();
    void print_timers(int sort_algorithm);
    template<typename T>
    void copy_unsorted(T *array_unsorted, T *array_sorted, int array_size);
    template<typename T>
    void sort(int sort_algorithm, T *array_unsorted, T *array_sorted, int array_size);
};


