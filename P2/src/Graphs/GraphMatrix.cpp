#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "GraphMatrix.h"
#include "GraphList.h"
using namespace std;

GraphMatrix::GraphMatrix() {
    srand(time(NULL));
}

GraphMatrix::~GraphMatrix() {
    deallocate();
}

void GraphMatrix::copyFromList(const GraphList& g) {
    deallocate();
    n = g.n;
    allocate();

    for (int i = 0; i < n; ++i) {
        for (const pair<int, int> &edge : g.v[i]) {
            int to = edge.first;
            int weight = edge.second;
            v[i][to] = weight;
        }
    }
}

void GraphMatrix::print() {
    cout << "\nAdjacency Matrix:\n";
    for (int i = 0; i < n; i++) {
        cout << "[";
        for (int j = 0; j < n; j++) {
            cout << v[i][j] << "\t";
        }
        cout << "]\n";
    }
}

void GraphMatrix::allocate() {
    v = new int*[n];
    for (int i = 0; i < n; i++) {
        v[i] = new int[n];
        for (int j = 0; j < n; j++) {
            v[i][j] = 0;
        }
    }
}

void GraphMatrix::deallocate() {
    if (v) {
        for (int i = 0; i < n; i++) {
            delete[] v[i];
        }
        delete[] v;
        v = nullptr;
    }
}
