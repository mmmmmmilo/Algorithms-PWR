#include <iostream>
#include "MST/MST.h"
#include "SSSP/SSSP.h"
#include "MaxFlow/MaxFlow.h"
using namespace std;



// Top-level menu for the program
void menu()
{
    MST mst;
    SSSP sssp;
    MaxFlow maxFlow;
    while (true)
    {
        int option;
        // Main options
        cout << "\n (1) Minimal spanning tree\n";
        cout << " (2) Single source shortest path\n";
        cout << " (3) Maximum flow\n";
        cout << " (4) Quit\n";

        cout << "To select problem enter a number from 1 to 4: ";
        cin >> option;
        while (option < 1 || option > 4)
        {
            cout << "Enter a valid number: ";
            cin >> option;
        }

        switch (option) {
            case 1:
                mst.menu(); // Open minimal spanning tree menu
                break;
            case 2:
                sssp.menu(); // Open single source shortest path menu
                break;
            case 3:
                maxFlow.menu(); // Open maximum flow menu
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
