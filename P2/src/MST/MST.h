#pragma once


#include "../Graphs/GraphList.h"
#include "../Graphs/GraphMatrix.h"

class MST {
    GraphList gList;
    GraphMatrix gMatrix;

public:
    void menu();

private:
    class DisjointSet;

    void primList(GraphList &g, bool printResult);
    void primMatrix(GraphMatrix &g, bool printResult);
    void kruskalList(GraphList &g, bool printResult);
    void kruskalMatrix(GraphMatrix &g, bool printResult);
};

