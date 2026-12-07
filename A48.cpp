// Problem 48: Ambulance Shortest-Time Route using ACO
#include <bits/stdc++.h>
using namespace std;

const int N = 7, SRC = 0, DST = 6, ANTS = 20, ITERS = 40;
string names[N] = {"Hospital", "IntA", "IntB", "IntC", "IntD", "IntE", "Emergency"};
double tMat[N][N] = {0}, pher[N][N];

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) pher[i][j] = 1.0;
    double edges[10][3] = {{0,1,3},{0,2,4.5},{1,3,4},{1,2,2},{2,4,3.5},{3,4,2.5},{3,5,5},{4,5,2},{4,6,6},{5,6,2.5}};
    for (int i = 0; i < 10; i++) tMat[(int)edges[i][0]][(int)edges[i][1]] = tMat[(int)edges[i][1]][(int)edges[i][0]] = edges[i][2];

    vector<int> bestPath;
    double bestTime = 1e18;

    for (int it = 0; it < ITERS; it++) {
        vector<vector<int>> paths(ANTS);
        vector<double> times(ANTS, 1e18);
        for (int k = 0; k < ANTS; k++) {
            bool vis[N] = {false};
            int cur = SRC; vis[cur] = true;
            vector<int> p = {cur};
            double tot = 0;
            while (cur != DST) {
                vector<pair<int, double>> cands;
                double sum = 0;
                for (int nxt = 0; nxt < N; nxt++) {
                    if (tMat[cur][nxt] > 0 && !vis[nxt]) {
                        double w = pher[cur][nxt] * pow(1.0 / tMat[cur][nxt], 2.0);
                        cands.push_back({nxt, w}); sum += w;
                    }
                }
                if (cands.empty()) break;
                double pick = rand01() * sum, acc = 0;
                int chosen = cands.back().first;
                for (auto c : cands) { acc += c.second; if (acc >= pick) { chosen = c.first; break; } }
                tot += tMat[cur][chosen];
                cur = chosen; vis[cur] = true; p.push_back(cur);
            }
            if (cur == DST) {
                paths[k] = p; times[k] = tot;
                if (tot < bestTime) { bestTime = tot; bestPath = p; }
            }
        }
        for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) pher[i][j] *= 0.6;
        for (int k = 0; k < ANTS; k++) if (times[k] < 1e17) {
            double dep = 50.0 / times[k];
            for (int s = 0; s + 1 < (int)paths[k].size(); s++) {
                pher[paths[k][s]][paths[k][s + 1]] += dep;
                pher[paths[k][s + 1]][paths[k][s]] += dep;
            }
        }
    }

    cout << "Optimized Ambulance Route: ";
    for (int i = 0; i < (int)bestPath.size(); i++)
        cout << names[bestPath[i]] << (i + 1 < (int)bestPath.size() ? " -> " : "\n");
    cout << "Travelling Time: " << bestTime << " minutes\n";
    return 0;
}
