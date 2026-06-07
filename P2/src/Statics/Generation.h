#pragma once

#include "../Graphs/GraphMatrix.h"
#include <vector>
using namespace std;

class Generation {
public:
    static int g_amount, v_amount;
    static float density;

    static void set_generation_data(bool directed);
    static vector<vector<int>> read_from_file(int mode);
};
