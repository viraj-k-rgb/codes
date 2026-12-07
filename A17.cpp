// Problem 17: Map Coloring using CSP (7 States, 4 Colors)
#include <bits/stdc++.h>
using namespace std;

const int N = 7;
string states[N] = {"S1", "S2", "S3", "S4", "S5", "S6", "S7"};
string colors[4] = {"Red", "Green", "Blue", "Yellow"};
int adj[N][N] = {0};
int colorAssign[N];

bool isSafe(int u, int c) {
    for (int v = 0; v < N; v++)
        if (adj[u][v] && colorAssign[v] == c) return false;
    return true;
}

bool solve(int u) {
    if (u == N) return true;
    for (int c = 0; c < 4; c++) {
        if (isSafe(u, c)) {
            colorAssign[u] = c;
            if (solve(u + 1)) return true;
            colorAssign[u] = -1;
        }
    }
    return false;
}

int main() {
    int borders[10][2] = {{0,1},{0,2},{1,2},{1,3},{2,3},{2,4},{2,5},{3,4},{4,5},{5,6}};
    for (int i = 0; i < 10; i++) {
        adj[borders[i][0]][borders[i][1]] = 1;
        adj[borders[i][1]][borders[i][0]] = 1;
    }
    fill(colorAssign, colorAssign + N, -1);

    if (solve(0)) {
        cout << "Map Coloring (CSP):\n";
        for (int i = 0; i < N; i++)
            cout << "  " << states[i] << " -> " << colors[colorAssign[i]] << "\n";
    } else {
        cout << "No valid coloring found.\n";
    }
    return 0;
}
