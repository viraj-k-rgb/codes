// Problem 7: Tourist Route Recommendation using A* Search
#include <bits/stdc++.h>
using namespace std;

const int N = 6;
string places[N] = {"Hotel", "Museum", "Garden", "OldFort", "Lake", "Palace"};
double h[N] = {12, 9, 7, 5, 3, 0};

int main() {
    double graph[N][N] = {0};
    graph[0][1] = graph[1][0] = 3.5;
    graph[0][2] = graph[2][0] = 5.0;
    graph[1][3] = graph[3][1] = 4.5;
    graph[2][3] = graph[3][2] = 3.0;
    graph[2][4] = graph[4][2] = 4.5;
    graph[3][4] = graph[4][3] = 2.5;
    graph[3][5] = graph[5][3] = 6.0;
    graph[4][5] = graph[5][4] = 3.0;

    int start = 0, goal = 5;
    double g[N], f[N];
    int parent[N];
    bool inOpen[N] = {false}, inClosed[N] = {false};

    for (int i = 0; i < N; i++) { g[i] = 1e9; f[i] = 1e9; parent[i] = -1; }
    g[start] = 0; f[start] = h[start]; inOpen[start] = true;

    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;
    pq.push({f[start], start});

    int iter = 0;
    while (!pq.empty()) {
        int u = pq.top().second; pq.pop();
        if (inClosed[u]) continue;
        inOpen[u] = false; inClosed[u] = true; iter++;

        if (u != goal) {
            for (int v = 0; v < N; v++) {
                if (graph[u][v] > 0 && !inClosed[v]) {
                    double ng = g[u] + graph[u][v];
                    if (ng < g[v]) {
                        g[v] = ng; f[v] = ng + h[v]; parent[v] = u;
                        inOpen[v] = true; pq.push({f[v], v});
                    }
                }
            }
        }

        cout << "Iteration " << iter << " (Expanded " << places[u] << "):\n  Open  : ";
        for (int i = 0; i < N; i++) if (inOpen[i]) cout << places[i] << "(f=" << f[i] << ") ";
        cout << "\n  Closed: ";
        for (int i = 0; i < N; i++) if (inClosed[i]) cout << places[i] << "(g=" << g[i] << ") ";
        cout << "\n";
        if (u == goal) break;
    }

    vector<int> path;
    for (int v = goal; v != -1; v = parent[v]) path.push_back(v);
    cout << "\nRecommended Route: ";
    for (int i = path.size() - 1; i >= 0; i--) cout << places[path[i]] << (i > 0 ? " -> " : "\n");
    cout << "Total Distance: " << g[goal] << " km\n";
    return 0;
}
