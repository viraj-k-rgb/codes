// Problem 59: Autonomous Warehouse Robot 6x6 Grid Navigation using A* Search
#include <bits/stdc++.h>
using namespace std;

const int N = 6;
int grid[N][N] = {
    {0,0,0,1,0,0}, {1,1,0,1,0,1}, {0,0,0,0,0,0},
    {0,1,1,1,1,0}, {0,0,0,0,1,0}, {1,1,0,0,0,0}
};
int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};

struct Node {
    int r, c, f;
    bool operator>(const Node& o) const { return f > o.f; }
};

int main() {
    int sr = 0, sc = 0, gr = 5, gc = 5;
    int g[N][N];
    pair<int, int> parent[N][N];
    bool closed[N][N] = {false};

    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++) { g[r][c] = 1e9; parent[r][c] = {-1, -1}; }

    priority_queue<Node, vector<Node>, greater<Node>> pq;
    g[sr][sc] = 0;
    pq.push({sr, sc, abs(sr - gr) + abs(sc - gc)});

    while (!pq.empty()) {
        Node cur = pq.top(); pq.pop();
        if (closed[cur.r][cur.c]) continue;
        closed[cur.r][cur.c] = true;
        if (cur.r == gr && cur.c == gc) break;

        for (int d = 0; d < 4; d++) {
            int nr = cur.r + dr[d], nc = cur.c + dc[d];
            if (nr >= 0 && nr < N && nc >= 0 && nc < N && grid[nr][nc] == 0 && !closed[nr][nc]) {
                int ng = g[cur.r][cur.c] + 1;
                if (ng < g[nr][nc]) {
                    g[nr][nc] = ng;
                    parent[nr][nc] = {cur.r, cur.c};
                    pq.push({nr, nc, ng + abs(nr - gr) + abs(nc - gc)});
                }
            }
        }
    }

    char disp[N][N];
    for (int r = 0; r < N; r++) for (int c = 0; c < N; c++) disp[r][c] = grid[r][c] ? '1' : '0';

    vector<pair<int, int>> path;
    for (pair<int, int> p = {gr, gc}; p.first != -1; p = parent[p.first][p.second]) {
        path.push_back(p);
        disp[p.first][p.second] = '*';
    }
    disp[sr][sc] = 'S'; disp[gr][gc] = 'G';

    cout << "A* Grid Path:\n";
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) cout << disp[r][c] << " ";
        cout << "\n";
    }
    cout << "Steps: " << path.size() - 1 << "\n";
    return 0;
}
