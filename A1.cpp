// Problem 1: Emergency Ambulance Dispatch using A* Search
#include <bits/stdc++.h>
using namespace std;

const int N = 7;
string names[N] = {"S", "A", "B", "C", "D", "E", "G"};
double x[N] = {0, 2, 1, 4, 3, 6, 7};
double y[N] = {0, 1, 3, 2, 5, 3, 5};

double heuristic(int current, int goal) {
    return sqrt((x[current] - x[goal]) * (x[current] - x[goal]) + (y[current] - y[goal]) * (y[current] - y[goal]));
}

int main() {
    double graph[N][N] = {0};
    graph[0][1] = graph[1][0] = 2.5;
    graph[0][2] = graph[2][0] = 3.5;
    graph[1][2] = graph[2][1] = 2.2;
    graph[1][3] = graph[3][1] = 2.5;
    graph[2][4] = graph[4][2] = 3.0;
    graph[3][4] = graph[4][3] = 3.2;
    graph[3][5] = graph[5][3] = 2.5;
    graph[4][6] = graph[6][4] = 4.2;
    graph[5][6] = graph[6][5] = 2.5;

    int start = 0, goal = 6;
    double g[N], f[N];
    int parent[N];
    bool inOpen[N] = {false}, inClosed[N] = {false};

    for (int i = 0; i < N; i++) {
        g[i] = 1e9;
        f[i] = 1e9;
        parent[i] = -1;
    }

    g[start] = 0;
    f[start] = heuristic(start, goal);
    inOpen[start] = true;

    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;
    pq.push({f[start], start});

    int iter = 0;
    while (!pq.empty()) {
        int current = pq.top().second;
        pq.pop();

        if (inClosed[current]) continue;
        inOpen[current] = false;
        inClosed[current] = true;
        iter++;

        if (current != goal) {
            for (int v = 0; v < N; v++) {
                if (graph[current][v] > 0 && !inClosed[v]) {
                    double newG = g[current] + graph[current][v];
                    if (newG < g[v]) {
                        g[v] = newG;
                        f[v] = newG + heuristic(v, goal);
                        parent[v] = current;
                        inOpen[v] = true;
                        pq.push({f[v], v});
                    }
                }
            }
        }

        cout << "Iteration " << iter << " (Expanded " << names[current] << "):\n";
        cout << "  Open List  : ";
        for (int i = 0; i < N; i++) if (inOpen[i]) cout << names[i] << "(f=" << f[i] << ") ";
        cout << "\n  Closed List: ";
        for (int i = 0; i < N; i++) if (inClosed[i]) cout << names[i] << "(g=" << g[i] << ") ";
        cout << "\n";

        if (current == goal) break;
    }

    vector<int> path;
    for (int v = goal; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());

    cout << "\nOptimal Ambulance Path: ";
    for (int i = 0; i < (int)path.size(); i++) {
        cout << names[path[i]];
        if (i + 1 < (int)path.size()) cout << " -> ";
    }
    cout << "\nTotal Travel Time: " << g[goal] << " minutes\n";
    return 0;
}
