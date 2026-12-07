// Problem 52: Warehouse Robot Pathfinding on 2D Grid using ACO
#include <bits/stdc++.h>
using namespace std;

const int R = 6, C = 6, ANTS = 25, ITERS = 40;
int grid[R][C] = {
    {0,0,0,1,0,0}, {1,1,0,1,0,1}, {0,0,0,0,0,0},
    {0,1,1,1,1,0}, {0,0,0,0,1,0}, {1,1,0,0,0,0}
};
double pher[R][C];
int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) pher[r][c] = 1.0;
    int sr = 0, sc = 0, gr = 5, gc = 5;
    vector<pair<int, int>> bestPath;

    for (int it = 0; it < ITERS; it++) {
        vector<vector<pair<int, int>>> paths(ANTS);
        for (int k = 0; k < ANTS; k++) {
            bool vis[R][C] = {false};
            int r = sr, c = sc, steps = 0;
            vis[r][c] = true;
            vector<pair<int, int>> p = {{r, c}};
            while ((r != gr || c != gc) && steps++ < 40) {
                vector<pair<int, int>> cands;
                vector<double> w;
                double sum = 0;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < R && nc >= 0 && nc < C && grid[nr][nc] == 0 && !vis[nr][nc]) {
                        double dg = hypot(nr - gr, nc - gc) + 0.5;
                        double wt = pher[nr][nc] / (dg * dg);
                        cands.push_back({nr, nc}); w.push_back(wt); sum += wt;
                    }
                }
                if (cands.empty()) break;
                double pick = rand01() * sum, acc = 0;
                int idx = cands.size() - 1;
                for (int i = 0; i < (int)cands.size(); i++) { acc += w[i]; if (acc >= pick) { idx = i; break; } }
                r = cands[idx].first; c = cands[idx].second;
                vis[r][c] = true; p.push_back({r, c});
            }
            if (r == gr && c == gc) {
                paths[k] = p;
                if (bestPath.empty() || p.size() < bestPath.size()) bestPath = p;
            }
        }
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) pher[r][c] *= 0.6;
        for (int k = 0; k < ANTS; k++) if (!paths[k].empty()) {
            double dep = 20.0 / paths[k].size();
            for (auto cell : paths[k]) pher[cell.first][cell.second] += dep;
        }
    }

    char disp[R][C];
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) disp[r][c] = (grid[r][c] ? '#' : '.');
    for (auto cell : bestPath) disp[cell.first][cell.second] = '*';
    disp[sr][sc] = 'S'; disp[gr][gc] = 'G';

    cout << "Warehouse Robot Path (ACO):\n";
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) cout << disp[r][c] << " ";
        cout << "\n";
    }
    return 0;
}
