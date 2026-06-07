#pragma once


#include <vector>
#include "GraphMatrix.h"
using namespace std;

class GraphList {
public:
    int min_range = 1;
    int max_range = 1024;
    int n;
    vector<vector<pair<int, int>>> v; // pair<neighbor, weight>

    GraphList();                            // Constructor
    ~GraphList();                           // Destructor

    void generate(int n, float density, bool directed, GraphMatrix &g);
    void generateFromEdges(int n, vector<vector<int>> e, GraphMatrix &g);
    void print();

private:
    int getRandomWeight();
    void removeEdgeFromPossibilities(int from, int to, vector<vector<int>> &possible_e);
};
