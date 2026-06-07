#pragma once


#include "../Graphs/GraphList.h"
#include "../Graphs/GraphMatrix.h"

class SSSP {
    GraphList gList;
    GraphMatrix gMatrix;

public:
    void menu();

private:
    void listDijkstra(GraphList &g, int start, bool printResult);
    void matrixDijkstra(GraphMatrix &g, int start, bool printResult);
    void listBellmanFord(GraphList &g, int start, bool printResult);
    void matrixBellmanFord(GraphMatrix &g, int start, bool printResult);

    void printPaths(const std::vector<int> &dist, const std::vector<int> &prev, int start);
};
