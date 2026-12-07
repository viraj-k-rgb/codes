// Problem 4: Hospital Delivery Robot using BFS and DFS
#include <bits/stdc++.h>
using namespace std;

const int N = 7;
const string buildingnames[N] = {"reception", "ward1", "ward2", "pharmacy", "corridor1", "corridor2", "room101"};

int bfs(int graph[N][N], int start, int dest) {
    bool visited[N] = {false};
    int parent[N];
    for (int i = 0; i < N; i++) parent[i] = -1;

    queue<int> q;
    q.push(start);
    visited[start] = true;
    int explored = 0;

    cout << "\nBFS Traversal: ";
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        explored++;

        cout << buildingnames[current];
        if (current == dest) break;
        cout << " -> ";

        for (int i = 0; i < N; i++) {
            if (graph[current][i] == 1 && !visited[i]) {
                visited[i] = true;
                parent[i] = current;
                q.push(i);
            }
        }
    }
    if (!visited[dest]) {
        cout << "\nNo traversal path found using BFS.\n";
        return explored;
    }

    vector<int> path;
    for (int v = dest; v != -1; v = parent[v]) path.push_back(v);

    cout << "\nBFS path: ";
    for (int i = path.size() - 1; i >= 0; i--) {
        cout << buildingnames[path[i]];
        if (i != 0) cout << " -> ";
    }
    cout << "\nNodes explored by BFS: " << explored << "\n";
    return explored;
}

int dfs(int graph[N][N], int start, int dest) {
    bool visited[N] = {false};
    int parent[N];
    for (int i = 0; i < N; i++) parent[i] = -1;

    stack<int> s;
    s.push(start);
    int explored = 0;

    cout << "\nDFS Traversal: ";
    while (!s.empty()) {
        int current = s.top();
        s.pop();
        if (visited[current]) continue;
        visited[current] = true;
        explored++;

        cout << buildingnames[current];
        if (current == dest) break;
        cout << " -> ";

        for (int i = N - 1; i >= 0; i--) {
            if (graph[current][i] == 1 && !visited[i]) {
                parent[i] = current;
                s.push(i);
            }
        }
    }
    if (!visited[dest]) {
        cout << "\nNo traversal path found using DFS.\n";
        return explored;
    }

    vector<int> path;
    for (int v = dest; v != -1; v = parent[v]) path.push_back(v);

    cout << "\nDFS path: ";
    for (int i = path.size() - 1; i >= 0; i--) {
        cout << buildingnames[path[i]];
        if (i != 0) cout << " -> ";
    }
    cout << "\nNodes explored by DFS: " << explored << "\n";
    return explored;
}

int main() {
    int graph[N][N] = {0};
    graph[0][4] = graph[4][0] = 1;
    graph[0][3] = graph[3][0] = 1;
    graph[1][4] = graph[4][1] = 1;
    graph[1][2] = graph[2][1] = 1;
    graph[2][5] = graph[5][2] = 1;
    graph[0][5] = graph[5][0] = 1;
    graph[5][6] = graph[6][5] = 1;

    int b = bfs(graph, 3, 6);
    int d = dfs(graph, 3, 6);

    cout << "\nComparison: BFS explored " << b << " nodes, DFS explored " << d << " nodes.\n";
    return 0;
}
