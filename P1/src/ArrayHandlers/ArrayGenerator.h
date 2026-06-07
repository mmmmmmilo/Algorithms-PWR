#pragma once
#include "../Sort/Algorithms/HeapSort.h"
#include <string>


class ArrayGenerator {
public:
    template<typename T>
    int get_array_from_file(T *&array_unsorted, T *&array_sorted, std::string file_path);
    template<typename T>
    void generate_array(T *&array, int array_size, int data_order);

private:
    HeapSort heapSort;

    template<class T>
    void set_array_order(T *array, int array_size, int data_order);
};
