#include "HeapSort.h"
#include <algorithm>
using namespace std;

// Heapify a subtree rooted at index i
// n is size of heap
// Maintains the max-heap property
template<typename T>
void heapify (T* array, int n, int i)
{
    int largest = i;            // Initialize largest as root
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    // If left child is larger than root
    if (left < n && array[left] > array[largest])
        largest = left;

    // If right child is larger than largest so far
    if (right < n && array[right] > array[largest])
        largest = right;

    // If largest is not root
    if (largest != i) {
        swap(array[i], array[largest]);

        // Recursively heapify the affected sub-tree
        heapify(array, n, largest);
    }
}


// Main function to do heap sort
template<typename T>
void HeapSort::sort(T *array, int array_size)
{
    // Build heap (rearrange array)
    for (int i = array_size / 2 - 1; i >= 0; i--)
        heapify(array, array_size, i);

    // One by one extract an element from heap
    for (int i = array_size - 1; i >= 0; --i) {
        // Move current root to end
        swap(array[0], array[i]);

        // call max heapify on the reduced heap
        heapify(array, i, 0);
    }
}

// Explicit template instantiations
template void HeapSort::sort<int>(int*, int);
template void HeapSort::sort<float>(float*, int);
