#include <iostream>
#include <queue>
#include <limits>
#include <chrono>
#include "SSSP.h"
#include "../Statics/Generation.h"

using namespace std;
using namespace std::chrono;

const int INF = numeric_limits<int>::max();

void SSSP::listDijkstra(GraphList &g, int start, bool printResult) {
    vector<int> dist(g.n, INF), prev(g.n, -1);
    dist[start] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        int d = pq.top().first, u = pq.top().second;
        pq.pop();
        if (d > dist[u]) continue;

        for (auto [v, w] : g.v[u]) {
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                prev[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (printResult) printPaths(dist, prev, start);
}

void SSSP::matrixDijkstra(GraphMatrix &g, int start, bool printResult) {
    vector<int> dist(g.n, INF), prev(g.n, -1);
    vector<bool> visited(g.n, false);
    dist[start] = 0;

    for (int i = 0; i < g.n; i++) {
        int u = -1;
        for (int j = 0; j < g.n; ++j)
            if (!visited[j] && (u == -1 || dist[j] < dist[u]))
                u = j;

        if (dist[u] == INF) break;
        visited[u] = true;

        for (int v = 0; v < g.n; v++) {
            if (g.v[u][v] != 0 && dist[v] > dist[u] + g.v[u][v]) {
                dist[v] = dist[u] + g.v[u][v];
                prev[v] = u;
            }
        }
    }

    if (printResult) printPaths(dist, prev, start);
}

void SSSP::listBellmanFord(GraphList &g, int start, bool printResult) {
    vector<int> dist(g.n, INF), prev(g.n, -1);
    dist[start] = 0;

    for (int i = 1; i < g.n; i++) {
        for (int u = 0; u < g.n; ++u) {
            for (auto [v, w] : g.v[u]) {
                if (dist[u] != INF && dist[v] > dist[u] + w) {
                    dist[v] = dist[u] + w;
                    prev[v] = u;
                }
            }
        }
    }

    // Check for negative-weight cycles
    for (int u = 0; u < g.n; u++) {
        for (auto [v, w] : g.v[u]) {
            if (dist[u] != INF && dist[v] > dist[u] + w) {
                cout << "Graph contains a negative-weight cycle.\n";
                return;
            }
        }
    }

    if (printResult) printPaths(dist, prev, start);
}

void SSSP::matrixBellmanFord(GraphMatrix &g, int start, bool printResult) {
    vector<int> dist(g.n, INF), prev(g.n, -1);
    dist[start] = 0;

    for (int i = 1; i < g.n; i++) {
        for (int u = 0; u < g.n; u++) {
            for (int v = 0; v < g.n; v++) {
                if (g.v[u][v] != 0 && dist[u] != INF && dist[v] > dist[u] + g.v[u][v]) {
                    dist[v] = dist[u] + g.v[u][v];
                    prev[v] = u;
                }
            }
        }
    }

    // Check for negative cycles
    for (int u = 0; u < g.n; u++) {
        for (int v = 0; v < g.n; v++) {
            if (g.v[u][v] != 0 && dist[u] != INF && dist[v] > dist[u] + g.v[u][v]) {
                cout << "Graph contains a negative-weight cycle.\n";
                return;
            }
        }
    }

    if (printResult) printPaths(dist, prev, start);
}

void SSSP::printPaths(const vector<int> &dist, const vector<int> &prev, int start) {
    cout << "\nShortest paths from vertex " << start << ":\n";
    for (int v = 0; v < dist.size(); v++) {
        cout << "To " << v << ": ";

        cout << "weight = " << dist[v] << ", path: ";
        vector<int> path;
        for (int u = v; u != -1; u = prev[u])
            path.push_back(u);
        for (int i = path.size() - 1; i >= 0; i--)
            cout << path[i] << (i > 0 ? " -> " : "\n");
    }
}

void SSSP::menu() {
    bool initialized = false;
    int start = 0;

    while (true)
    {
        int option;
        // Display options for single array operations
        cout << "\n (1) Load a graph from a file\n";
        cout << " (2) Generate graphs and find single source shortest paths\n";
        cout << " (3) Print the latest graph as an adjacency list and adjacency matrix\n";
        cout << " (4) Print the single source shortest path\n";
        cout << " (5) Return to menu\n";

        cout << "To pick an option enter a number from 1 to 5: ";
        cin >> option;
        while (option < 1 || option > 5)
        {
            cout << "Enter a valid number: ";
            cin >> option;
        }

        switch (option)
        {
            case 1: {
                // Load graph from a file
                vector<vector<int>> graph_data = Generation::read_from_file(2);
                if (graph_data.empty()) {
                    break;
                }
                start = graph_data[0][1];
                gList.generateFromEdges(graph_data[0][0], graph_data, gMatrix);
                initialized = true;
                break;
            }
            case 2: {
                // Generate array based on user-defined parameters
                Generation::set_generation_data(false);
                initialized = true;
                start = 0;

                //Perform dijkstra and bellman-ford algorithms on generated graphs and count their average time
                double SSSPTime[] = {0, 0, 0, 0};
                auto tStart = high_resolution_clock::now();
                for (int i = 0; i < Generation::g_amount; i++) {
                    gList.generate(Generation::v_amount, Generation::density, true, gMatrix);
                    tStart = high_resolution_clock::now();
                    listDijkstra(gList, 0, false);
                    SSSPTime[0] += duration<double>(high_resolution_clock::now() - tStart).count();
                    tStart = high_resolution_clock::now();
                    matrixDijkstra(gMatrix, 0, false);
                    SSSPTime[1] += duration<double>(high_resolution_clock::now() - tStart).count();
                    tStart = high_resolution_clock::now();
                    listBellmanFord(gList, 0, false);
                    SSSPTime[2] += duration<double>(high_resolution_clock::now() - tStart).count();
                    tStart = high_resolution_clock::now();
                    matrixBellmanFord(gMatrix, 0, false);
                    SSSPTime[3] += duration<double>(high_resolution_clock::now() - tStart).count();
                }

                cout << "\nDijkstra's algorithm on adjacency list average time: " << SSSPTime[0] / Generation::g_amount;
                cout << "\nDijkstra's algorithm on adjacency matrix average time: " << SSSPTime[1] / Generation::g_amount;
                cout << "\nBellman-ford's algorithm on adjacency list average time: " << SSSPTime[2] / Generation::g_amount;
                cout << "\nBellman-ford's algorithm on adjacency matrix average time: " << SSSPTime[3] / Generation::g_amount << "\n";
                break;
            }
            case 3: {
                // Check if the graph exists
                if (!initialized) {
                    cout << "\nThere is no graph to print.\n";
                    break;
                }
                // Print the latest graph
                gList.print();
                gMatrix.print();
                break;
            }
            case 4: {
                // Check if the graph exists
                if (!initialized) {
                    cout << "\nThere is no minimal spanning tree to print.\n";
                    break;
                }

                // Display options for single array operations
                int algorithm = 0;
                cout << "\n (1) Print SSP found with Dijkstra's algorithm on adjacency list\n";
                cout << " (2) Print SSP found with Dijkstra's algorithm on adjacency matrix\n";
                cout << " (3) Print SSP found with Bellman-Ford's algorithm on adjacency list\n";
                cout << " (4) Print SSP found with Bellman-Ford's algorithm on adjacency matrix\n";

                cout << "To pick an option enter a number from 1 to 4: ";
                cin >> algorithm;
                while (algorithm < 1 || algorithm > 4) {
                    cout << "Enter a valid number: ";
                    cin >> algorithm;
                }

                switch (algorithm) {
                    case 1:
                        listDijkstra(gList, start, true);
                        break;
                    case 2:
                        matrixDijkstra(gMatrix, start, true);
                        break;
                    case 3:
                        listBellmanFord(gList, start, true);
                        break;
                    default:
                        matrixBellmanFord(gMatrix, start, true);
                }
                break;
            }
            default:
                // Return to previous menu
                return;
        }
    }
}
