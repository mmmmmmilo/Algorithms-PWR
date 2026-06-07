#include <vector>
#include <queue>
#include <stack>
#include <climits>
#include <iostream>
#include <chrono>
#include "MaxFlow.h"
#include "../Statics/Generation.h"
using namespace std;
using namespace std::chrono;

// ----------- BFS and DFS for MATRIX --------------

bool bfsMatrix(vector<vector<int>> &rGraph, int s, int t, vector<int> &parent) {
    int n = rGraph.size();
    vector<bool> visited(n, false);
    queue<int> q;
    q.push(s);
    visited[s] = true;
    parent[s] = -1;

    while (!q.empty()) {
        int u = q.front(); q.pop();

        for (int v = 0; v < n; ++v) {
            if (!visited[v] && rGraph[u][v] > 0) {
                parent[v] = u;
                visited[v] = true;
                if (v == t) return true;
                q.push(v);
            }
        }
    }
    return false;
}

bool dfsMatrix(vector<vector<int>> &rGraph, int s, int t, vector<int> &parent) {
    int n = rGraph.size();
    vector<bool> visited(n, false);
    stack<int> st;
    st.push(s);
    visited[s] = true;
    parent[s] = -1;

    while (!st.empty()) {
        int u = st.top(); st.pop();

        for (int v = 0; v < n; ++v) {
            if (!visited[v] && rGraph[u][v] > 0) {
                parent[v] = u;
                visited[v] = true;
                if (v == t) return true;
                st.push(v);
            }
        }
    }
    return false;
}

void MaxFlow::fordFulkersonMatrix(GraphMatrix &g, int s, int t, bool printResult, bool useBFS) {
    vector<vector<int>> rGraph(g.n, vector<int>(g.n));
    for (int i = 0; i < g.n; i++)
        for (int j = 0; j < g.n; j++)
            rGraph[i][j] = g.v[i][j];

    vector<int> parent(g.n);
    int max_flow = 0;

    auto search = useBFS ? bfsMatrix : dfsMatrix;

    while (search(rGraph, s, t, parent)) {
        int path_flow = INT_MAX;
        for (int v = t; v != s; v = parent[v])
            path_flow = min(path_flow, rGraph[parent[v]][v]);

        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            rGraph[u][v] -= path_flow;
            rGraph[v][u] += path_flow;
        }

        max_flow += path_flow;
    }

    if (printResult)
        cout << "\nMax bandwidth (matrix): " << max_flow << "\n";
}

// ----------- BFS and DFS for LIST --------------

bool bfsList(vector<vector<pair<int, int>>> &rGraph, int s, int t, vector<int> &parent, int n) {
    vector<bool> visited(n, false);
    queue<int> q;
    q.push(s);
    visited[s] = true;
    parent[s] = -1;

    while (!q.empty()) {
        int u = q.front(); q.pop();

        for (auto &[v, cap] : rGraph[u]) {
            if (!visited[v] && cap > 0) {
                parent[v] = u;
                visited[v] = true;
                if (v == t) return true;
                q.push(v);
            }
        }
    }
    return false;
}

bool dfsList(vector<vector<pair<int, int>>> &rGraph, int s, int t, vector<int> &parent, int n) {
    vector<bool> visited(n, false);
    stack<int> st;
    st.push(s);
    visited[s] = true;
    parent[s] = -1;

    while (!st.empty()) {
        int u = st.top(); st.pop();

        for (auto &[v, cap] : rGraph[u]) {
            if (!visited[v] && cap > 0) {
                parent[v] = u;
                visited[v] = true;
                if (v == t) return true;
                st.push(v);
            }
        }
    }
    return false;
}

void MaxFlow::fordFulkersonList(GraphList &g, int s, int t, bool printResult, bool useBFS) {
    int n = g.n;
    vector<vector<pair<int, int>>> rGraph(g.n);
    for (int i = 0; i < g.n; i++) {
        for (auto [v, w] : g.v[i]) {
            rGraph[i].push_back({v, w});
        }
    }

    vector<int> parent(n);
    int max_flow = 0;

    auto search = useBFS ? bfsList : dfsList;

    while (search(rGraph, s, t, parent, n)) {
        int path_flow = INT_MAX;

        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            for (auto &[w, cap] : rGraph[u]) {
                if (w == v) {
                    path_flow = min(path_flow, cap);
                    break;
                }
            }
        }

        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            for (auto &[w, cap] : rGraph[u]) {
                if (w == v) {
                    cap -= path_flow;
                    break;
                }
            }
            for (auto &[w, cap] : rGraph[v]) {
                if (w == u) {
                    cap += path_flow;
                    break;
                }
            }
        }

        max_flow += path_flow;
    }

    if (printResult)
        cout << "\nMax bandwidth (list): " << max_flow << "\n";
}

void MaxFlow::menu() {
    bool initialized = false;
    int start, end;

    while (true)
    {
        int option;
        // Display options for single array operations
        cout << "\n (1) Load a graph from a file\n";
        cout << " (2) Generate graphs and find the maximum flow\n";
        cout << " (3) Print the latest graph as an adjacency list and adjacency matrix\n";
        cout << " (4) Print the maximum flow\n";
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
                vector<vector<int>> graph_data = Generation::read_from_file(3);
                if (graph_data.empty()) {
                    break;
                }
                start = graph_data[0][1];
                end = graph_data[0][2];
                gList.generateFromEdges(graph_data[0][0], graph_data, gMatrix);
                initialized = true;
                break;
            }
            case 2: {
                // Generate graph based on user-defined parameters
                Generation::set_generation_data(true);
                initialized = true;
                start = 0;
                end = Generation::v_amount - 1;

                //Perform dijkstra and bellman-ford algorithms on generated graphs and count their average time
                double SSSPTime[] = {0, 0, 0, 0};
                auto tStart = high_resolution_clock::now();
                for (int i = 0; i < Generation::g_amount; i++) {
                    gList.generate(Generation::v_amount, Generation::density, false, gMatrix);
                    tStart = high_resolution_clock::now();
                    fordFulkersonList(gList, 0, Generation::v_amount - 1, false, true);
                    SSSPTime[0] += duration<double>(high_resolution_clock::now() - tStart).count();
                    tStart = high_resolution_clock::now();
                    fordFulkersonMatrix(gMatrix, 0, Generation::v_amount - 1, false, true);
                    SSSPTime[1] += duration<double>(high_resolution_clock::now() - tStart).count();
                    tStart = high_resolution_clock::now();
                    fordFulkersonList(gList, 0, Generation::v_amount - 1, false, false);
                    SSSPTime[2] += duration<double>(high_resolution_clock::now() - tStart).count();
                    tStart = high_resolution_clock::now();
                    fordFulkersonMatrix(gMatrix, 0, Generation::v_amount - 1, false, false);
                    SSSPTime[3] += duration<double>(high_resolution_clock::now() - tStart).count();
                }

                cout << "\nFord-Fulkerson's algorithm on adjacency list with BFS average time: " << SSSPTime[0] / Generation::g_amount;
                cout << "\nFord-Fulkerson's algorithm on adjacency matrix with BFS average time: " << SSSPTime[1] / Generation::g_amount;
                cout << "\nFord-Fulkerson's algorithm on adjacency list with DFS average time: " << SSSPTime[2] / Generation::g_amount;
                cout << "\nFord-Fulkerson's algorithm on adjacency matrix with DFS average time: " << SSSPTime[3] / Generation::g_amount << "\n";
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
                cout << "\n (1) Print maximum flow found on adjacency list using BFS\n";
                cout << " (2) Print maximum flow found on adjacency matrix using BFS\n";
                cout << " (3) Print maximum flow found on adjacency list using DFS\n";
                cout << " (4) Print maximum flow found on adjacency matrix using DFS\n";

                cout << "To pick an option enter a number from 1 to 4: ";
                cin >> algorithm;
                while (algorithm < 1 || algorithm > 4) {
                    cout << "Enter a valid number: ";
                    cin >> algorithm;
                }

                switch (algorithm) {
                    case 1:
                        fordFulkersonList(gList, start, end, true, true);
                        break;
                    case 2:
                        fordFulkersonMatrix(gMatrix, start, end, true, true);
                        break;
                    case 3:
                        fordFulkersonList(gList, start, end, true, false);
                        break;
                    default:
                        fordFulkersonMatrix(gMatrix, start, end, true, false);
                }
                break;
            }
            default:
                // Return to previous menu
                return;
        }
    }
}

