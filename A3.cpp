// Problem 3: Campus Evacuation Route Finder using BFS and DFS
#include <bits/stdc++.h>
using namespace std;

const int N = 7;
string buildings[N] = {"CS Block", "Library", "Admin", "Cafeteria", "Lab", "Auditorium", "Assembly Point"};

int bfs(int graph[N][N], int start, int dest) {
    bool visited[N] = {false};
    int parent[N];
    for (int i = 0; i < N; i++) parent[i] = -1;

    queue<int> q;
    q.push(start);
    visited[start] = true;

    cout << "\nBFS Traversal: ";
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        cout << buildings[curr];
        if (curr == dest) break;
        cout << " -> ";

        for (int i = 0; i < N; i++) {
            if (graph[curr][i] == 1 && !visited[i]) {
                visited[i] = true;
                parent[i] = curr;
                q.push(i);
            }
        }
    }

    vector<int> path;
    for (int v = dest; v != -1; v = parent[v]) path.push_back(v);

    cout << "\nBFS Evacuation Path: ";
    for (int i = path.size() - 1; i >= 0; i--) {
        cout << buildings[path[i]];
        if (i != 0) cout << " -> ";
    }
    cout << "\nEdges in BFS path: " << path.size() - 1 << "\n";
    return path.size() - 1;
}

int dfs(int graph[N][N], int start, int dest) {
    bool visited[N] = {false};
    int parent[N];
    for (int i = 0; i < N; i++) parent[i] = -1;

    stack<int> s;
    s.push(start);

    cout << "\nDFS Traversal: ";
    while (!s.empty()) {
        int curr = s.top();
        s.pop();
        if (visited[curr]) continue;
        visited[curr] = true;

        cout << buildings[curr];
        if (curr == dest) break;
        cout << " -> ";

        for (int i = N - 1; i >= 0; i--) {
            if (graph[curr][i] == 1 && !visited[i]) {
                parent[i] = curr;
                s.push(i);
            }
        }
    }

    vector<int> path;
    for (int v = dest; v != -1; v = parent[v]) path.push_back(v);

    cout << "\nDFS Evacuation Path: ";
    for (int i = path.size() - 1; i >= 0; i--) {
        cout << buildings[path[i]];
        if (i != 0) cout << " -> ";
    }
    cout << "\nEdges in DFS path: " << path.size() - 1 << "\n";
    return path.size() - 1;
}

int main() {
    int graph[N][N] = {0};
    graph[0][1] = graph[1][0] = 1;
    graph[0][2] = graph[2][0] = 1;
    graph[1][3] = graph[3][1] = 1;
    graph[1][4] = graph[4][1] = 1;
    graph[2][5] = graph[5][2] = 1;
    graph[3][6] = graph[6][3] = 1;
    graph[4][5] = graph[5][4] = 1;
    graph[5][6] = graph[6][5] = 1;

    int bfsEdges = bfs(graph, 0, 6);
    int dfsEdges = dfs(graph, 0, 6);

    cout << "\nComparison: BFS (" << bfsEdges << " edges) vs DFS (" << dfsEdges << " edges).\n";
    cout << "BFS finds the shortest path in terms of number of edges.\n";
    return 0;
}
