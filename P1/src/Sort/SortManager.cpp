#include <chrono>
#include <iostream>
#include "SortManager.h"
using namespace std;
using namespace std::chrono;

// Constructor sets all sort times to 0
SortManager::SortManager()
{
    for (int i = 0; i < 8; i++)
    {
        sort_time[i] = 0;
    }
}

// Print timing statistics for sorting algorithms
void SortManager::print_timers(int sort_algorithm)
{
    string sort_algorithms_names[] = {
            "Insertion sort",
            "Heap sort",
            "Shell sort using Hibbard gap sequence",
            "Shell sort using Sedgewick gap sequence",
            "Quick sort using left most element as a pivot",
            "Quick sort using right most element as a pivot",
            "Quick sort using middle element as a pivot",
            "Quick sort using random element as a pivot"
    };

    if (sort_algorithm == 0)
    {
        cout << "\n";
        for (int i = 0; i < 8; i++)
        {
            // Display average time in milliseconds
            cout << sort_algorithms_names[i] << " average time: " << (sort_time[i] / sort_count) * 1000 << "ms\n";
            sort_time[i] = 0;
        }
    }
    else
    {
        // Display specific algorithm time
        cout << "\n" << sort_algorithms_names[sort_algorithm - 1] << " time: " << sort_time[sort_algorithm - 1] << "ms\n";
        sort_time[sort_algorithm - 1] = 0;
    }
    sort_count = 0;
}

// Helper function to copy unsorted array to sorted buffer
template<typename T>
void SortManager::copy_unsorted(T *array_unsorted, T *array_sorted, int array_size)
{
    for (int i = 0; i < array_size; i++)
    {
        array_sorted[i] = array_unsorted[i];
    }
}

// Executes specified sort algorithm and measures time
// If algorithm ID is 0, runs all available sorting algorithms
template<typename T>
void SortManager::sort(int sort_algorithm, T *array_unsorted, T *array_sorted, int array_size)
{
    auto start = high_resolution_clock::now();
    switch (sort_algorithm) {
        case 1: {
            copy_unsorted(array_unsorted, array_sorted, array_size);
            start = high_resolution_clock::now();
            insertionSort.sort(array_sorted, array_size);
            sort_time[sort_algorithm - 1] += duration<double>(high_resolution_clock::now() - start).count();
            break;
        }
        case 2: {
            copy_unsorted(array_unsorted, array_sorted, array_size);
            start = high_resolution_clock::now();
            heapSort.sort(array_sorted, array_size);
            sort_time[sort_algorithm - 1] += duration<double>(high_resolution_clock::now() - start).count();
            break;
        }
        case 3:
        case 4: {
            copy_unsorted(array_unsorted, array_sorted, array_size);
            start = high_resolution_clock::now();
            shellSort.sort(array_sorted, array_size, sort_algorithm - 2);
            sort_time[sort_algorithm - 1] += duration<double>(high_resolution_clock::now() - start).count();
            break;
        }
        case 5:
        case 6:
        case 7:
        case 8: {
            copy_unsorted(array_unsorted, array_sorted, array_size);
            start = high_resolution_clock::now();
            quickSort.sort(array_sorted, array_size, sort_algorithm - 4);
            sort_time[sort_algorithm - 1] += duration<double>(high_resolution_clock::now() - start).count();
            break;
        }
        default: {
            // Run all sorting algorithms
            copy_unsorted(array_unsorted, array_sorted, array_size);
            start = high_resolution_clock::now();
            insertionSort.sort(array_sorted, array_size);
            sort_time[0] += duration<double>(high_resolution_clock::now() - start).count();

            copy_unsorted(array_unsorted, array_sorted, array_size);
            start = high_resolution_clock::now();
            heapSort.sort(array_sorted, array_size);
            sort_time[1] += duration<double>(high_resolution_clock::now() - start).count();

            copy_unsorted(array_unsorted, array_sorted, array_size);
            start = high_resolution_clock::now();
            shellSort.sort(array_sorted, array_size, 1);
            sort_time[2] += duration<double>(high_resolution_clock::now() - start).count();

            copy_unsorted(array_unsorted, array_sorted, array_size);
            start = high_resolution_clock::now();
            shellSort.sort(array_sorted, array_size, 2);
            sort_time[3] += duration<double>(high_resolution_clock::now() - start).count();

            copy_unsorted(array_unsorted, array_sorted, array_size);
            start = high_resolution_clock::now();
            quickSort.sort(array_sorted, array_size, 1);
            sort_time[4] += duration<double>(high_resolution_clock::now() - start).count();

            copy_unsorted(array_unsorted, array_sorted, array_size);
            start = high_resolution_clock::now();
            quickSort.sort(array_sorted, array_size, 2);
            sort_time[5] += duration<double>(high_resolution_clock::now() - start).count();

            copy_unsorted(array_unsorted, array_sorted, array_size);
            start = high_resolution_clock::now();
            quickSort.sort(array_sorted, array_size, 3);
            sort_time[6] += duration<double>(high_resolution_clock::now() - start).count();

            copy_unsorted(array_unsorted, array_sorted, array_size);
            start = high_resolution_clock::now();
            quickSort.sort(array_sorted, array_size, 4);
            sort_time[7] += duration<double>(high_resolution_clock::now() - start).count();
        }
    }

    sort_count++;
}

// Explicit template instantiations
template void SortManager::copy_unsorted<int>(int*, int*, int);
template void SortManager::copy_unsorted<float>(float*, float*, int);
template void SortManager::sort<int>(int, int*, int*, int);
template void SortManager::sort<float>(int, float*, float*, int);
