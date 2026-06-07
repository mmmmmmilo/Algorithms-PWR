#include "InsertionSort.h"

// Sorts an array of elements of type T in ascending order using the insertion sort algorithm.
template<typename T>
void InsertionSort::sort(T *array, int array_size)
{
    for (int i = 1; i < array_size; i++)
    {
        float key = array[i];  // Store the current element to be compared and inserted
        int j = i - 1;

        // Shift elements of the sorted portion of the array that are greater than key
        // to one position ahead to make space for key
        while (j >= 0 && array[j] > key)
        {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;  // Insert the key at the correct position
    }
}

// Explicit template instantiations
template void InsertionSort::sort<int>(int*, int);
template void InsertionSort::sort<float>(float*, int);
