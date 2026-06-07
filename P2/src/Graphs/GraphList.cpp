#include "GraphList.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

GraphList::GraphList() {
    srand(time(NULL));
}

GraphList::~GraphList() {
    v.clear();
}

void GraphList::generate(int n, float density, bool directed, GraphMatrix &g) {
    this->n = n;
    v.clear();
    v.resize(n);

    // Create a vector of possible edges
    vector<vector<int>> possible_e;
    possible_e.resize(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j) {
                possible_e[i].push_back(j);
            }
        }
    }

    // Ensure the graph is connected
    for (int i = 1; i < n; i++) {
        int to = possible_e[i][rand() % i];
        int weight = getRandomWeight();
        v[i].emplace_back(to, weight);
        removeEdgeFromPossibilities(i, to, possible_e);
        if (!directed) {
            v[to].emplace_back(i, weight);
            removeEdgeFromPossibilities(to, i, possible_e);
        }
    }

    // Calculate max and desired edge count
    int max_edges = directed ? n * (n - 1) : n * (n - 1) / 2;
    int desired_edges = int(density * max_edges);
    int current_edges = n - 1;

    // Add more edges until desired density
    while (current_edges < desired_edges) {
        int from = rand() % n;
        while (possible_e[from].empty()) {
            from = (from + 1) % n;
        }
        int to = possible_e[from][rand() % possible_e[from].size()];

        int weight = getRandomWeight();
        v[from].emplace_back(to, weight);
        removeEdgeFromPossibilities(from, to, possible_e);
        if (!directed) {
            v[to].emplace_back(from, weight);
            removeEdgeFromPossibilities(to, from, possible_e);
        }
        current_edges++;
    }

    g.copyFromList(*this);
}

void GraphList::generateFromEdges(int n, vector<vector<int>> e, GraphMatrix &g)
{
    this->n = n;
    v.clear();
    v.resize(n);

    for (int i = 1; i < e.size(); i++)
    {
        v[e[i][0]].push_back({e[i][1], e[i][2]});
    }

    g.copyFromList(*this);
}

void GraphList::print() {
    cout << "\nAdjacency List:\n";
    for (int i = 0; i < n; ++i) {
        cout << i << ": ";
        for (const auto &p : v[i]) {
            cout << "(" << p.first << ", " << p.second << ") ";
        }
        cout << "\n";
    }
}

int GraphList::getRandomWeight() {
    return min_range + rand() % (max_range - min_range + 1);
}

void GraphList::removeEdgeFromPossibilities(int from, int to, vector<vector<int>> &possible_e) {
    int left = 0;
    int right = static_cast<int>(possible_e.size()) - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (possible_e[from][mid] == to) {
            possible_e[from].erase(possible_e[from].begin() + mid);
            return;
        }
        if (possible_e[from][mid] < to) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
}