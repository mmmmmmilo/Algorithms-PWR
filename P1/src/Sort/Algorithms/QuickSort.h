#pragma once


class QuickSort {
public:
    QuickSort();
    template<typename T>
    void sort(T *array, int array_size, int pivot_type);
};


