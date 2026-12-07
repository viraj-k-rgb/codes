// Problem 8: Tourist Route Recommendation using Greedy Best First Search
#include <bits/stdc++.h>
using namespace std;

const int N = 6;
string places[N] = {"Hotel", "Museum", "Garden", "OldFort", "Lake", "Palace"};
double h[N] = {12, 8, 6.5, 4, 2.5, 0};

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
    bool visited[N] = {false};
    int parent[N];
    for (int i = 0; i < N; i++) parent[i] = -1;

    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;
    pq.push({h[start], start});
    visited[start] = true;

    cout << "Greedy BFS Expansion: ";
    while (!pq.empty()) {
        int u = pq.top().second; pq.pop();
        cout << places[u];
        if (u == goal) { cout << "\n"; break; }
        cout << " -> ";

        for (int v = 0; v < N; v++) {
            if (graph[u][v] > 0 && !visited[v]) {
                visited[v] = true;
                parent[v] = u;
                pq.push({h[v], v});
            }
        }
    }

    vector<int> path;
    double dist = 0;
    for (int v = goal; v != -1; v = parent[v]) {
        path.push_back(v);
        if (parent[v] != -1) dist += graph[parent[v]][v];
    }

    cout << "Recommended Route: ";
    for (int i = path.size() - 1; i >= 0; i--) cout << places[path[i]] << (i > 0 ? " -> " : "\n");
    cout << "Total Distance: " << dist << " km\n";
    return 0;
}
