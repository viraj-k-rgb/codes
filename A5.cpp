// Problem 5: Municipal Water Supply Network Connectivity using BFS and DFS
#include <bits/stdc++.h>
using namespace std;

const int N = 7;
string junctions[N] = {"Reservoir", "Pump1", "JuncA", "JuncB", "Residential", "IsolatedTank", "ClosedValve"};

void bfs(int graph[N][N], int start, int target) {
    bool visited[N] = {false};
    int parent[N];
    for (int i = 0; i < N; i++) parent[i] = -1;

    queue<int> q;
    q.push(start);
    visited[start] = true;

    cout << "BFS Visited Junctions: ";
    while (!q.empty()) {
        int u = q.front(); q.pop();
        cout << junctions[u] << " ";
        for (int v = 0; v < N; v++) {
            if (graph[u][v] == 1 && !visited[v]) {
                visited[v] = true;
                parent[v] = u;
                q.push(v);
            }
        }
    }
    cout << "\n";

    if (visited[target]) {
        vector<int> path;
        for (int v = target; v != -1; v = parent[v]) path.push_back(v);
        cout << "Water reaches " << junctions[target] << " via BFS: ";
        for (int i = path.size() - 1; i >= 0; i--) {
            cout << junctions[path[i]] << (i > 0 ? " -> " : "\n");
        }
    } else {
        cout << "Water cannot reach " << junctions[target] << ".\n";
    }

    cout << "Unreachable Junctions: ";
    for (int i = 0; i < N; i++) if (!visited[i]) cout << junctions[i] << " ";
    cout << "\n";
}

void dfs(int graph[N][N], int start, int target) {
    bool visited[N] = {false};
    int parent[N];
    for (int i = 0; i < N; i++) parent[i] = -1;

    stack<int> s;
    s.push(start);

    cout << "\nDFS Visited Junctions: ";
    while (!s.empty()) {
        int u = s.top(); s.pop();
        if (visited[u]) continue;
        visited[u] = true;
        cout << junctions[u] << " ";
        for (int v = N - 1; v >= 0; v--) {
            if (graph[u][v] == 1 && !visited[v]) {
                parent[v] = u;
                s.push(v);
            }
        }
    }
    cout << "\n";

    if (visited[target]) {
        vector<int> path;
        for (int v = target; v != -1; v = parent[v]) path.push_back(v);
        cout << "Water reaches " << junctions[target] << " via DFS: ";
        for (int i = path.size() - 1; i >= 0; i--) {
            cout << junctions[path[i]] << (i > 0 ? " -> " : "\n");
        }
    }
}

int main() {
    int graph[N][N] = {0};
    graph[0][1] = graph[1][0] = 1;
    graph[1][2] = graph[2][1] = 1;
    graph[1][3] = graph[3][1] = 1;
    graph[2][4] = graph[4][2] = 1;
    graph[3][4] = graph[4][3] = 1;
    graph[5][6] = graph[6][5] = 1;

    bfs(graph, 0, 4);
    dfs(graph, 0, 4);
    return 0;
}
