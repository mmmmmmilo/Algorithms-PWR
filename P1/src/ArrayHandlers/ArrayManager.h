#pragma once
#include "ArrayGenerator.h"
#include "../Sort/SortManager.h"


class ArrayManager {
public:
    ArrayGenerator arrayGenerator;
    SortManager sortManager;

    int *int_unsorted = new int[0], *int_sorted = new int[0];
    float *float_unsorted = new float[0], *float_sorted = new float[0];
    int array_size, data_type, data_order;
    bool is_sorted, is_data_set = false;

    void get_data_from_file();
    void set_data_for_generation();
    void generate_array();
    void call_print_array(bool sorted);
    void sort(int sort_algorithm);

private:
    template<typename T>
    void print_array(T *array);
};


