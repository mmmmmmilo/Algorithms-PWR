#include <iostream>
#include <queue>
#include <algorithm>
#include <chrono>
#include <climits>
#include "MST.h"
#include "../Statics/Generation.h"
using namespace std;
using namespace std::chrono;


struct Edge {
    int u, v, weight;
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
    bool operator>(const Edge& other) const {
        return weight > other.weight;
    }
};

//----PRIM----

void MST::primList(GraphList &g, bool printResult) {
    int n = g.n;
    vector<bool> visited(n, false);
    vector<int> minWeight(n, INT_MAX);
    vector<int> parent(n, -1);

    // Minimalna kolejka priorytetowa (waga, wierzchołek)
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

    minWeight[0] = 0;
    pq.push({0, 0});

    int mst_weight = 0;
    vector<Edge> mst_edges;

    while (!pq.empty()) {
        int u = pq.top().second;
        int weight = pq.top().first;
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;
        mst_weight += weight;

        if (parent[u] != -1) {
            mst_edges.push_back({parent[u], u, weight});
        }

        for (auto &edge : g.v[u]) {
            int v = edge.first;
            int w = edge.second;

            if (!visited[v] && w < minWeight[v]) {
                minWeight[v] = w;
                parent[v] = u;
                pq.push({w, v});
            }
        }
    }

    if (!printResult) return;

    cout << "\nMST edges:\n";
    for (auto &e : mst_edges) {
        cout << e.u << " - " << e.v << ": " << e.weight << "\n";
    }
    cout << "MST total weight: " << mst_weight << "\n";
}

void MST::primMatrix(GraphMatrix &g, bool printResult = false) {
    vector<int> key(g.n, INT_MAX);       // Minimum weights
    vector<int> parent(g.n, -1);         // To store MST
    vector<bool> inMST(g.n, false);      // Visited nodes

    key[0] = 0;  // Start from vertex 0

    for (int count = 0; count < g.n - 1; count++) {
        // Pick the minimum key vertex not yet in MST
        int u = -1, minKey = INT_MAX;
        for (int v = 0; v < g.n; ++v) {
            if (!inMST[v] && key[v] < minKey) {
                minKey = key[v];
                u = v;
            }
        }

        if (u == -1) break; // All vertices processed

        inMST[u] = true;

        // Update key and parent for adjacent vertices
        for (int v = 0; v < g.n; v++) {
            if (g.v[u][v] && !inMST[v] && g.v[u][v] < key[v]) {
                key[v] = g.v[u][v];
                parent[v] = u;
            }
        }
    }

    // End the method for time measurements
    if (!printResult) {
        return;
    }

    // Print MST
    int mst_weight = 0;
    cout << "\nMST edges\n";
    for (int v = 1; v < g.n; v++) {
        if (parent[v] != -1) {
            cout << parent[v] << " - " << v << ": " << g.v[v][parent[v]] << "\n";
            mst_weight += g.v[v][parent[v]];
        }
    }
    cout << "MST total weight: " << mst_weight << "\n";
}

//----KRUSKAL----

class MST::DisjointSet {
    vector<int> parent, rank;
public:
    DisjointSet(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < parent.size(); i++) {
            parent[i] = i;
        }
    }
    int find(int u) {
        if (u != parent[u])
            parent[u] = find(parent[u]);
        return parent[u];
    }
    bool unite(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v) return false;
        if (rank[u] < rank[v]) swap(u, v);
        parent[v] = u;
        if (rank[u] == rank[v]) rank[u]++;
        return true;
    }
};

void MST::kruskalList(GraphList &g, bool printResult = false)
{
    int n = g.n;
    vector<Edge> edges;
    vector<vector<bool>> seen(n, vector<bool>(n, false));

    for (int u = 0; u < n; ++u) {
        for (const auto& [v, weight] : g.v[u]) {
            if (!seen[u][v] && !seen[v][u]) {
                edges.push_back({u, v, weight});
                seen[u][v] = seen[v][u] = true;
            }
        }
    }

    sort(edges.begin(), edges.end());
    DisjointSet ds(n);

    // End the method for time measurements
    if (!printResult) {
        return;
    }

    // Print MST
    int mst_weight = 0;
    cout << "\nMST edges:\n";
    for (Edge& e : edges) {
        if (ds.unite(e.u, e.v)) {
            cout << e.u << " - " << e.v << ": " << e.weight << ")\n";
            mst_weight += e.weight;
        }
    }
    cout << "MST total weight: " << mst_weight << "\n";
}

void MST::kruskalMatrix(GraphMatrix& g, bool printResult = false) {
    int n = g.n;
    vector<Edge> edges;
    for (int u = 0; u < n; ++u) {
        for (int v = u + 1; v < n; ++v) {
            if (g.v[u][v])
                edges.push_back({u, v, g.v[u][v]});
        }
    }

    sort(edges.begin(), edges.end());
    DisjointSet ds(n);

    // End the method for time measurements
    if (!printResult) {
        return;
    }

    // Print MST
    int mst_weight = 0;
    cout << "\nMST edges:\n";
    for (const auto& e : edges) {
        if (ds.unite(e.u, e.v)) {
            cout << e.u << " - " << e.v << " (weight: " << e.weight << ")\n";
            mst_weight += e.weight;
        }
    }
    cout << "MST total weight: " << mst_weight << "\n";
}

void MST::menu() {
    bool initialized = false;
    while (true)
    {
        int option;
        // Display options for single array operations
        cout << "\n (1) Load a graph from a file\n";
        cout << " (2) Generate graphs and create them minimal spanning trees\n";
        cout << " (3) Print the latest graph as an adjacency list and adjacency matrix\n";
        cout << " (4) Print the latest minimal spanning tree\n";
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
                vector<vector<int>> graph_data = Generation::read_from_file(1);
                if (graph_data.empty()) {
                    break;
                }
                gList.generateFromEdges(graph_data[0][0], graph_data, gMatrix);
                initialized = true;
                break;
            }
            case 2: {
                // Generate graph based on user-defined parameters
                Generation::set_generation_data(false);
                initialized = true;

                //Perform prim and kruskal algorithms on generated graphs and count their average time
                double MSTTime[] = {0, 0, 0, 0};
                auto start = high_resolution_clock::now();
                for (int i = 0; i < Generation::g_amount; i++) {
                    gList.generate(Generation::v_amount, Generation::density, false, gMatrix);
                    start = high_resolution_clock::now();
                    primList(gList, false);
                    MSTTime[0] += duration<double>(high_resolution_clock::now() - start).count();
                    start = high_resolution_clock::now();
                    primMatrix(gMatrix, false);
                    MSTTime[1] += duration<double>(high_resolution_clock::now() - start).count();
                    start = high_resolution_clock::now();
                    kruskalList(gList, false);
                    MSTTime[2] += duration<double>(high_resolution_clock::now() - start).count();
                    start = high_resolution_clock::now();
                    kruskalMatrix(gMatrix, false);
                    MSTTime[3] += duration<double>(high_resolution_clock::now() - start).count();
                }

                cout << "\nPrim's algorithm on adjacency list average time: " << MSTTime[0] / Generation::g_amount;
                cout << "\nPrim's algorithm on adjacency matrix average time: " << MSTTime[1] / Generation::g_amount;
                cout << "\nKruskal's algorithm on adjacency list average time: " << MSTTime[2] / Generation::g_amount;
                cout << "\nKruskal's algorithm on adjacency matrix average time: " << MSTTime[3] / Generation::g_amount << "\n";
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
                cout << "\n (1) Print MST generated with Prim's algorithm on adjacency list\n";
                cout << " (2) Print MST generated with Prim's algorithm on adjacency matrix\n";
                cout << " (3) Print MST generated with Kruskal's algorithm on adjacency list\n";
                cout << " (4) Print MST generated with Kruskal's algorithm on adjacency matrix\n";

                cout << "To pick an option enter a number from 1 to 4: ";
                cin >> algorithm;
                while (algorithm < 1 || algorithm > 4) {
                    cout << "Enter a valid number: ";
                    cin >> algorithm;
                }

                switch (algorithm) {
                    case 1:
                        primList(gList, true);
                        break;
                    case 2:
                        primMatrix(gMatrix, true);
                        break;
                    case 3:
                        kruskalList(gList, true);
                        break;
                    default:
                        kruskalMatrix(gMatrix, true);
                }
                break;
            }
            default:
                // Return to previous menu
                return;
        }
    }
}
