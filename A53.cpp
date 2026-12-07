// Problem 53: EV Route Planning with Charging Stations using ACO
#include <bits/stdc++.h>
using namespace std;

const int N = 7, SRC = 0, DST = 6, ANTS = 25, ITERS = 40;
double MAX_BAT = 50.0;
string names[N] = {"Start", "CityA", "Charger1", "CityB", "Charger2", "CityC", "Dest"};
bool isCharger[N] = {false, false, true, false, true, false, false};
double distM[N][N] = {0}, pher[N][N];

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) pher[i][j] = 1.0;
    double edges[11][3] = {
        {0,1,20},{0,2,25},{1,2,15},{1,3,25},{2,3,20},{2,4,30},
        {3,4,15},{3,5,25},{4,5,20},{4,6,35},{5,6,20}
    };
    for (int i = 0; i < 11; i++) distM[(int)edges[i][0]][(int)edges[i][1]] = distM[(int)edges[i][1]][(int)edges[i][0]] = edges[i][2];

    vector<int> bestRoute;
    double bestDist = 1e18;

    for (int it = 0; it < ITERS; it++) {
        vector<vector<int>> routes(ANTS);
        vector<double> dists(ANTS, 1e18);
        for (int k = 0; k < ANTS; k++) {
            bool vis[N] = {false};
            int cur = SRC; vis[cur] = true;
            double bat = MAX_BAT, tot = 0;
            vector<int> p = {cur};
            while (cur != DST) {
                vector<pair<int, double>> cands;
                double sum = 0;
                for (int nxt = 0; nxt < N; nxt++) {
                    if (distM[cur][nxt] > 0 && !vis[nxt] && bat >= distM[cur][nxt]) {
                        double w = pher[cur][nxt] / (distM[cur][nxt] * distM[cur][nxt]);
                        cands.push_back({nxt, w}); sum += w;
                    }
                }
                if (cands.empty()) break;
                double pick = rand01() * sum, acc = 0;
                int chosen = cands.back().first;
                for (auto c : cands) { acc += c.second; if (acc >= pick) { chosen = c.first; break; } }
                bat -= distM[cur][chosen];
                tot += distM[cur][chosen];
                cur = chosen; vis[cur] = true;
                if (isCharger[cur]) bat = MAX_BAT;
                p.push_back(cur);
            }
            if (cur == DST) {
                routes[k] = p; dists[k] = tot;
                if (tot < bestDist) { bestDist = tot; bestRoute = p; }
            }
        }
        for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) pher[i][j] *= 0.6;
        for (int k = 0; k < ANTS; k++) if (dists[k] < 1e17) {
            double dep = 100.0 / dists[k];
            for (int s = 0; s + 1 < (int)routes[k].size(); s++) {
                pher[routes[k][s]][routes[k][s + 1]] += dep;
                pher[routes[k][s + 1]][routes[k][s]] += dep;
            }
        }
    }

    cout << "Optimized EV Route: ";
    for (int i = 0; i < (int)bestRoute.size(); i++)
        cout << names[bestRoute[i]] << (i + 1 < (int)bestRoute.size() ? " -> " : "\n");
    cout << "Total Distance: " << bestDist << " km\n";
    return 0;
}
