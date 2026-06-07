#pragma once
#include "../Graphs/GraphMatrix.h"
#include "../Graphs/GraphList.h"

class MaxFlow {
    GraphList gList;
    GraphMatrix gMatrix;

public:
    void menu();

private:
    void fordFulkersonMatrix(GraphMatrix &g, int s, int t, bool printResult, bool useBFS);
    void fordFulkersonList(GraphList &g, int s, int t, bool printResult, bool useBFS);
};