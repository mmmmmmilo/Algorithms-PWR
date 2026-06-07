#include "ShellSort.h"
#include <cmath>
using namespace std;

// Helper function to generate gap sequences based on selected algorithm
void generate_gaps(int array_size, int gap_sequence, int* gaps, int& num_gaps)
{
    num_gaps = 0;
    if (gap_sequence == 1) // Hibbard's sequence: 1, 3, 7, 15, 31, ...
    {
        for (int k = 1; ; k++) {
            int gap = (1 << k) - 1;
            if (gap > array_size)
                break;
            gaps[num_gaps++] = gap;
        }
    }
    else // Sedgewick's sequence: 1, 5, 19, 41, 109, ...
    {
        for (int k = 0; ; k++) {
            int gap = (int)(pow(4, k + 1) - 3 * pow(2, k + 1) + 1);
            if (k == 0) // Ensure the first gap is 1
            {
                gap = 1;
            }
            if (gap > array_size)
                break;
            gaps[num_gaps++] = gap;
        }
    }
}

// gap_sequence: 1 for Hibbard, 2 for Sedgewick
template<typename T>
void ShellSort::sort(T* array, int array_size, int gap_sequence)
{
    int gaps[20];        // Array to hold the generated gap sequence
    int num_gaps;        // Total number of gaps

    generate_gaps(array_size, gap_sequence, gaps, num_gaps); // Generate gaps

    // Iterate over the gaps in decreasing order
    for (int g = num_gaps - 1; g >= 0; g--)
    {
        int gap = gaps[g];
        // Perform a gapped insertion sort for this gap
        for (int i = gap; i < array_size; i++) {
            float temp = array[i];
            int j = i;
            // Shift earlier gap-sorted elements up until the correct position for array[i] is found
            while (j >= gap && array[j - gap] > temp) {
                array[j] = array[j - gap];
                j -= gap;
            }
            array[j] = temp; // Place temp at its correct location
        }
    }
}

// Explicit template instantiations
template void ShellSort::sort<int>(int*, int, int);
template void ShellSort::sort<float>(float*, int, int);