// Problem 49: Network Routing using ACO (10 Routers)
#include <bits/stdc++.h>
using namespace std;

const int N = 10, SRC = 0, DST = 9, ANTS = 25, ITERS = 40;
double costM[N][N] = {0}, pher[N][N];

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) pher[i][j] = 1.0;
    double edges[15][4] = {
        {0,1,4,2},{0,2,2,1},{1,3,5,3},{1,4,10,4},{2,3,3,2},{2,5,8,3},{3,4,2,1},{3,6,6,2},
        {4,7,4,2},{5,6,3,1},{5,8,5,2},{6,7,2,1},{6,9,7,3},{7,9,3,1},{8,9,4,2}
    };
    for (int i = 0; i < 15; i++)
        costM[(int)edges[i][0]][(int)edges[i][1]] = costM[(int)edges[i][1]][(int)edges[i][0]] = edges[i][2] + 0.5 * edges[i][3];

    vector<int> bestPath;
    double bestCost = 1e18;

    for (int it = 0; it < ITERS; it++) {
        vector<vector<int>> paths(ANTS);
        vector<double> costs(ANTS, 1e18);
        for (int k = 0; k < ANTS; k++) {
            bool vis[N] = {false};
            int cur = SRC; vis[cur] = true;
            vector<int> p = {cur};
            double tot = 0;
            while (cur != DST) {
                vector<pair<int, double>> cands;
                double sum = 0;
                for (int nxt = 0; nxt < N; nxt++) {
                    if (costM[cur][nxt] > 0 && !vis[nxt]) {
                        double w = pher[cur][nxt] * pow(1.0 / costM[cur][nxt], 2.0);
                        cands.push_back({nxt, w}); sum += w;
                    }
                }
                if (cands.empty()) break;
                double pick = rand01() * sum, acc = 0;
                int chosen = cands.back().first;
                for (auto c : cands) { acc += c.second; if (acc >= pick) { chosen = c.first; break; } }
                tot += costM[cur][chosen];
                cur = chosen; vis[cur] = true; p.push_back(cur);
            }
            if (cur == DST) {
                paths[k] = p; costs[k] = tot;
                if (tot < bestCost) { bestCost = tot; bestPath = p; }
            }
        }
        for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) pher[i][j] *= 0.6;
        for (int k = 0; k < ANTS; k++) if (costs[k] < 1e17) {
            double dep = 50.0 / costs[k];
            for (int s = 0; s + 1 < (int)paths[k].size(); s++) {
                pher[paths[k][s]][paths[k][s + 1]] += dep;
                pher[paths[k][s + 1]][paths[k][s]] += dep;
            }
        }
    }

    cout << "Optimized Path: ";
    for (int i = 0; i < (int)bestPath.size(); i++)
        cout << "R" << bestPath[i] << (i + 1 < (int)bestPath.size() ? " -> " : "\n");
    cout << "Minimum Routing Cost: " << bestCost << "\n";
    return 0;
}
