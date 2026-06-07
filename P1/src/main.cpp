#include <iostream>
#include "ArrayHandlers/ArrayManager.h"
using namespace std;

// Function to let user pick a sorting algorithm and possibly a specific configuration
int pick_sorting_algorithm()
{
    int option;
    // Display sorting algorithm choices
    cout << "\n (1) Insertion sort\n";
    cout << " (2) Heap sort\n";
    cout << " (3) Shell sort\n";
    cout << " (4) Quick sort\n";

    // Prompt user for input and validate it
    cout << "To pick a sorting algorithm enter a number from 1 to 4: ";
    cin >> option;
    while (option < 1 || option > 4)
    {
        cout << "Enter a valid number: ";
        cin >> option;
    }

    // If Shell sort is selected, allow user to pick a gap sequence
    if (option == 3)
    {
        int gap_sequence;
        cout << "\n (1) Hibbard\n";
        cout << " (2) Sedgewick\n";

        cout << "To pick a gap sequence enter a number from 1 to 2: ";
        cin >> gap_sequence;
        while (gap_sequence < 1 || gap_sequence > 2)
        {
            cout << "Enter a valid number: ";
            cin >> gap_sequence;
        }

        // Adjust option to differentiate between gap sequence choices
        gap_sequence--;
        option += gap_sequence;
    }
    // If Quick sort is selected, allow user to choose pivot strategy
    else if (option == 4)
    {
        int pivot;
        cout << "\n (1) Left most element\n";
        cout << " (2) Right most element\n";
        cout << " (3) Middle element\n";
        cout << " (4) Random element\n";

        cout << "To pick a pivot enter a number from 1 to 4: ";
        cin >> pivot;
        while (pivot < 1 || pivot > 4)
        {
            cout << "Enter a valid number: ";
            cin >> pivot;
        }

        // Offset the base option to encode pivot type
        option += pivot;
    }

    return option;
}

// Function to interact with a single array
void single_array()
{
    ArrayManager arrayManager;
    while (true)
    {
        int option;
        // Display options for single array operations
        cout << "\n (1) Load an array from a file\n";
        cout << " (2) Generate a new array\n";
        cout << " (3) Print the unsorted array\n";
        cout << " (4) Sort the array\n";
        cout << " (5) Print the sorted array\n";
        cout << " (6) Return to menu\n";

        cout << "To pick an option enter a number from 1 to 6: ";
        cin >> option;
        while (option < 1 || option > 6)
        {
            cout << "Enter a valid number: ";
            cin >> option;
        }

        switch (option)
        {
            case 1:
                // Load array from file
                arrayManager.get_data_from_file();
                break;
            case 2:
                // Generate array based on user-defined parameters
                arrayManager.set_data_for_generation();
                arrayManager.generate_array();
                break;
            case 3:
                // Print the unsorted array
                arrayManager.call_print_array(false);
                break;
            case 4: {
                // Check if there's an array to sort
                if (!arrayManager.is_data_set) {
                    cout << "\nThere is no array to sort.\n";
                    break;
                }
                // Pick sorting algorithm and perform sorting
                int sort_algorithm = pick_sorting_algorithm();
                arrayManager.sort(sort_algorithm);
                arrayManager.sortManager.print_timers(sort_algorithm);
                break;
            }
            case 5:
                // Display sorted array if available
                if (!arrayManager.is_sorted)
                {
                    cout << "\nThe array is not sorted.\n";
                    break;
                }
                arrayManager.call_print_array(true);
                break;
            default:
                // Return to previous menu
                return;
        }
    }
}

// Function to sort multiple arrays for performance measurement
void sort_multiple_arrays(int &amount_of_arrays, ArrayManager &arrayManager)
{
    cout << "\nEnter the amount of arrays to sort from 1 to 1000: ";
    cin >> amount_of_arrays;
    while (amount_of_arrays < 1 || amount_of_arrays > 1000)
    {
        cout << "Enter a valid amount: ";
        cin >> amount_of_arrays;
    }

    arrayManager.set_data_for_generation();

    // Generate and sort arrays in a loop
    for (int i = 0; i < amount_of_arrays; i++)
    {
        arrayManager.generate_array();
        arrayManager.sort(0); // Using default sorting algorithm
    }

    // Print sorting timing statistics
    arrayManager.sortManager.print_timers(0);
}

// Function to handle menu for working with multiple arrays
void multiple_arrays()
{
    ArrayManager arrayManager;
    int amount_of_arrays;

    // Initial sorting operation
    sort_multiple_arrays(amount_of_arrays, arrayManager);
    while (true)
    {
        int option;
        // Options related to previously sorted arrays
        cout << "\n (1) Print the last array unsorted\n";
        cout << " (2) Print the last array sorted\n";
        cout << " (3) Sort multiple arrays again\n";
        cout << " (4) Return to menu\n";

        cout << "To pick an option enter a number from 1 to 4: ";
        cin >> option;
        while (option < 1 || option > 4)
        {
            cout << "Enter a valid number: ";
            cin >> option;
        }

        switch(option)
        {
            case 1:
                arrayManager.call_print_array(false); // Print unsorted
                break;
            case 2:
                arrayManager.call_print_array(true); // Print sorted
                break;
            case 3:
                sort_multiple_arrays(amount_of_arrays, arrayManager); // Sort again
                break;
            default:
                return; // Back to main menu
        }
    }
}

// Top-level menu for the program
void menu()
{
    while (true)
    {
        int option;
        // Main options
        cout << "\n (1) Sort a single array\n";
        cout << " (2) Measure algorithms' speed on multiple arrays\n";
        cout << " (3) Quit\n";

        cout << "To pick an option enter a number from 1 to 3: ";
        cin >> option;
        while (option < 1 || option > 3)
        {
            cout << "Enter a valid number: ";
            cin >> option;
        }

        switch (option) {
            case 1:
                single_array(); // Go to single array menu
                break;
            case 2:
                multiple_arrays(); // Go to multiple arrays menu
                break;
            default:
                return; // Exit program
        }
    }
}

// Program entry point
int main()
{
    menu(); // Start the main menu
}
