#include "QuickSort.h"
#include <ctime>
#include <algorithm>
using namespace std;

// Constructor that sets random seed
QuickSort::QuickSort()
{
    srand(time(NULL));
}

// Helper function responsible for choosing pivot based on the received type
int choose_pivot(int low, int high, int pivot_type)
{
    switch (pivot_type) {
        case 1: return low;
        case 2: return high;
        case 3: return low + (high - low) / 2;
        case 4: return low + rand() % (high - low + 1);
        default: return low;
    }
}

// Partition function for QuickSort
// It chooses the last element as the pivot and rearranges elements
// such that all smaller than pivot are on the left, and greater on the right
template<typename T>
int partition(T* array, int low, int high, int pivot_type)
{
    int pivot_index = choose_pivot(low, high, pivot_type);
    float pivot_value = array[pivot_index];
    swap(array[pivot_index], array[high]);
    int store_index = low;

    for (int i = low; i < high; ++i) {
        if (array[i] < pivot_value) {
            swap(array[i], array[store_index]);
            store_index++;
        }
    }

    swap(array[store_index], array[high]);
    return store_index;
}

// Recursive implementation of QuickSort for float arrays
template<typename T>
void quicksort(T* array, int low, int high, int pivot_type)
{
    if (low < high) {
        // pi is partitioning index
        int pi = partition(array, low, high, pivot_type);

        // Recursively sort elements before and after partition
        quicksort(array, low, pi - 1, pivot_type);
        quicksort(array, pi + 1, high, pivot_type);
    }
}

// Wrapper function to start QuickSort on a full array
template<typename T>
void QuickSort::sort(T* array, int array_size, int pivot_type)
{
    quicksort(array, 0, array_size - 1, pivot_type);
}

// Explicit template instantiations
template void QuickSort::sort<int>(int*, int, int);
template void QuickSort::sort<float>(float*, int, int);