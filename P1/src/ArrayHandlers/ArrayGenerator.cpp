#include "ArrayGenerator.h"
#include <random>
#include <type_traits>
#include <fstream>
#include <iostream>
using namespace std;

// Reads an array from a given file and initializes both unsorted and sorted arrays.
template <typename T>
int ArrayGenerator::get_array_from_file(T *&array_unsorted, T *&array_sorted, string file_path) {
    ifstream data_file(file_path);
    if (!data_file.is_open())
    {
        cout << "\n [ERROR] Couldn't open a file\n";
        return 0;
    }

    // Clean up any previously allocated memory
    delete[] array_unsorted;
    delete[] array_sorted;

    // Read size of the array
    int array_size;
    data_file >> array_size;

    // Allocate memory for new arrays
    array_unsorted = new T[array_size];
    array_sorted = new T[array_size];

    // Fill the unsorted array with data from file
    for (int i = 0; i < array_size; i++)
    {
        data_file >> array_unsorted[i];
    }
    return array_size;
}

// Sorts the array in different orders based on the specified data_order value.
template<class T>
void ArrayGenerator::set_array_order(T *array, int array_size, int data_order)
{
    switch (data_order){
        case 1:
            // Random order (no sorting needed)
            break;
        case 2:
            // Fully ascending
            heapSort.sort(array, array_size);
            break;
        case 3:
            // Fully descending
            heapSort.sort(array, array_size);
            for (int i = 0; i < array_size / 2; i++)
            {
                swap(array[i], array[array_size - 1 - i]);
            }
            break;
        case 4:
            // Partially sorted ascending (33%)
            heapSort.sort(array, array_size * 0.33);
            break;
        default:
            // Partially sorted ascending (66%)
            heapSort.sort(array, array_size * 0.66);
    }
}

// Generates a random array of specified size and order.
template <typename T>
void ArrayGenerator::generate_array(T *&array, int array_size, int data_order)
{
    // Clean up any existing array memory
    delete[] array;
    array = new T[array_size];

    random_device rd; // Random device used as seed

    // Generate either integers or floats based on template type
    if constexpr (is_integral_v<T>)
    {
        uniform_int_distribution<T> dist(-65536, 65536);
        for (int i = 0; i < array_size; i++)
        {
            array[i] = dist(rd);
        }
    }
    else
    {
        uniform_real_distribution<T> dist(-65536.0, 65536.0);
        for (int i = 0; i < array_size; i++)
        {
            array[i] = dist(rd);
        }
    }

    // Set the desired order of the array
    set_array_order(array, array_size, data_order);
}

// Explicit template instantiations
template int ArrayGenerator::get_array_from_file<int>(int*&, int*&, string);
template int ArrayGenerator::get_array_from_file<float>(float*&, float*&, string);
template void ArrayGenerator::set_array_order<int>(int*, int, int);
template void ArrayGenerator::set_array_order<float>(float*, int, int);
template void ArrayGenerator::generate_array<int>(int*&, int, int);
template void ArrayGenerator::generate_array<float>(float*&, int, int);
