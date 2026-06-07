#include "ArrayManager.h"
#include <algorithm>
#include <iostream>
using namespace std;

// Prompts user to select data type and file path, then loads array data from file.
void ArrayManager::get_data_from_file() {
    string file_path;

    // Prompt for data type
    cout << "\n (1) Int\n";
    cout << " (2) Float\n";
    cout << "To pick the data type enter a number from 1 to 2: ";
    cin >> data_type;
    while (data_type < 1 || data_type > 2)
    {
        cout << "Enter a valid number: ";
        cin >> data_type;
    }

    // Prompt for file path
    cout << "\nEnter the path to a file: ";
    cin >> file_path;

    // Load array from file depending on selected data type
    bool read_successful;
    if (data_type == 1)
    {
        array_size = arrayGenerator.get_array_from_file(int_unsorted, int_sorted, file_path);
        read_successful = array_size > 0;
    }
    else
    {
        array_size = arrayGenerator.get_array_from_file(float_unsorted, float_sorted, file_path);
        read_successful = array_size > 0;
    }

    is_data_set = read_successful;
    if (read_successful)
    {
        is_sorted = false; // Reset sorted flag if read was successful
    }
}

// Prompts user for data generation configuration.
void ArrayManager::set_data_for_generation()
{
    // Prompt for array size
    cout << "\nEnter the size of an array from 1 to 1000000: ";
    cin >> array_size;
    while (array_size < 1 || array_size > 1000000)
    {
        cout << "Enter a valid size: ";
        cin >> array_size;
    }

    // Prompt for data type
    cout << "\n (1) Int\n";
    cout << " (2) Float\n";
    cout << "To pick the data type enter a number from 1 to 2: ";
    cin >> data_type;
    while (data_type < 1 || data_type > 2)
    {
        cout << "Enter a valid number: ";
        cin >> data_type;
    }

    // Prompt for data order
    cout << "\n (1) Random elements\n";
    cout << " (2) Elements sorted ascending \n";
    cout << " (3) Elements sorted descending\n";
    cout << " (4) Elements partially sorted ascending (33%)\n";
    cout << " (5) Elements partially sorted ascending (66%)\n";
    cout << "To pick the data order enter a number from 1 to 5: ";
    cin >> data_order;
    while (data_order < 1 || data_order > 5)
    {
        cout << "Enter a valid number: ";
        cin >> data_order;
    }

    is_data_set = true; // Mark that configuration is complete
}

// Generates the array based on the configured parameters.
void ArrayManager::generate_array()
{
    is_sorted = false; // Reset sorted flag
    if (data_type == 1)
    {
        delete[] int_sorted; // Clean up old sorted array
        int_sorted = new int[array_size];
        arrayGenerator.generate_array(int_unsorted, array_size, data_order);
    }
    else
    {
        delete[] float_sorted;
        float_sorted = new float[array_size];
        arrayGenerator.generate_array(float_unsorted, array_size, data_order);
    }
}

// Templated method to print array contents.
template <typename T>
void ArrayManager::print_array(T *array)
{
    cout << "\n[";
    for (int i = 0; i < array_size; i++)
    {
        cout << array[i];
        if (i != array_size - 1)
        {
            cout << ";  ";
        }
    }
    cout << "]\n";
}

// Chooses which array to print based on sorted flag.
void ArrayManager::call_print_array(bool sorted)
{
    if (!sorted)
    {
        if (data_type == 1)
        {
            print_array(int_unsorted);
        }
        else
        {
            print_array(float_unsorted);
        }
    }
    else
    {
        if (data_type == 1)
        {
            print_array(int_sorted);
        }
        else
        {
            print_array(float_sorted);
        }
    }
}

// Calls sorting method from SortManager.
void ArrayManager::sort(int sort_algorithm)
{
    is_sorted = true;
    if (data_type == 1)
    {
        sortManager.sort(sort_algorithm, int_unsorted, int_sorted, array_size);
    }
    else
    {
        sortManager.sort(sort_algorithm, float_unsorted, float_sorted, array_size);
    }
}

// Explicit template instantiations
template void ArrayManager::print_array<int>(int*);
template void ArrayManager::print_array<float>(float*);
