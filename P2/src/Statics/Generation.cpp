#include <iostream>
#include <fstream>
#include "Generation.h"
using namespace std;

// Initialization of static variables
int Generation::v_amount = 0;
int Generation::g_amount = 0;
float Generation::density = 0;

void Generation::set_generation_data(bool directed) {
    // Set the graphs amount
    cout << "\nEnter the amount of graphs from 1 to 100: ";
    cin >> g_amount;
    while (g_amount < 1 || g_amount > 100) {
        cout << "Enter a valid amount: ";
        cin >> g_amount;
    }

    // Set the amount of vertices
    cout << "\nEnter the amount of vertices from 2 to 4000: ";
    cin >> v_amount;
    while (v_amount < 2 || v_amount > 4000) {
        cout << "Enter a valid amount: ";
        cin >> v_amount;
    }

    // Calculate graph's minimal density
    float min_d = float(v_amount - 1) / float(v_amount * (v_amount - 1)) * 100;
    if (!directed) {
        min_d *= 2;
    }

    // Set the graph's density
    cout << "\nEnter the graph's density in percentages from " << min_d << " to 100: ";
    cin >> density;
    while (density < min_d || density > 100) {
        cout << "Enter a valid density: ";
        cin >> density;
    }
    density /= 100;
}

vector<vector<int>> Generation::read_from_file(int mode) {
    string file_path;
    vector<int> basic_data;
    vector<vector<int>> data;

    // Prompt for file path
    cout << "\nEnter the path to a file: ";
    cin >> file_path;

    // Load array from file depending on selected problem
    ifstream data_file(file_path);
    if (!data_file.is_open())
    {
        cout << "\n [ERROR] Couldn't open a file\n";
        return data;
    }

    // Read amount of vertices and edges
    int e;
    data_file >> e;
    data_file >> v_amount;
    basic_data.push_back(v_amount);

    // Read starting and finishing vertex
    if (mode > 1) {
        int h;
        data_file >> h;
        basic_data.push_back(h);
        if (mode == 3) {
            data_file >> h;
            basic_data.push_back(h);
        }
    }
    data.push_back(basic_data);

    // Read edges
    for (int i = 0; i < e; i++) {
        vector <int> data_i;
        for (int j = 0; j < 3; j++) {
            int x;
            data_file >> x;
            data_i.push_back(x);
        }
        data.push_back(data_i);
    }

    return data;
}
