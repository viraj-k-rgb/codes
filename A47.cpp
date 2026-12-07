// Problem 47: Logistics Delivery TSP using ACO (Warehouse + 10 Customers)
#include <bits/stdc++.h>
using namespace std;

const int N = 11, ANTS = 20, ITERS = 50;
double px[N] = {50, 10, 25, 80, 90, 40, 65, 15, 85, 30, 70};
double py[N] = {50, 20, 75, 15, 85, 10, 90, 55, 45, 35, 60};
double distM[N][N], pher[N][N];

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            distM[i][j] = hypot(px[i] - px[j], py[i] - py[j]);
            pher[i][j] = 1.0;
        }

    vector<int> bestTour;
    double bestLen = 1e18;

    for (int it = 1; it <= ITERS; it++) {
        vector<vector<int>> tours(ANTS);
        vector<double> lens(ANTS, 0);

        for (int k = 0; k < ANTS; k++) {
            bool vis[N] = {false};
            int cur = 0; vis[0] = true; tours[k].push_back(0);
            for (int step = 1; step < N; step++) {
                double w[N] = {0}, sum = 0;
                for (int nxt = 0; nxt < N; nxt++) {
                    if (!vis[nxt]) {
                        w[nxt] = pher[cur][nxt] * pow(1.0 / (distM[cur][nxt] + 1e-6), 2.5);
                        sum += w[nxt];
                    }
                }
                double pick = rand01() * sum, acc = 0;
                int chosen = -1;
                for (int nxt = 0; nxt < N; nxt++) {
                    if (!vis[nxt]) { acc += w[nxt]; if (acc >= pick) { chosen = nxt; break; } }
                }
                if (chosen == -1) for (int nxt = 0; nxt < N; nxt++) if (!vis[nxt]) { chosen = nxt; break; }
                lens[k] += distM[cur][chosen];
                cur = chosen; vis[cur] = true; tours[k].push_back(cur);
            }
            lens[k] += distM[cur][0]; tours[k].push_back(0);
            if (lens[k] < bestLen) { bestLen = lens[k]; bestTour = tours[k]; }
        }
        for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) pher[i][j] *= 0.5;
        for (int k = 0; k < ANTS; k++) {
            double dep = 100.0 / lens[k];
            for (int s = 0; s + 1 < (int)tours[k].size(); s++) {
                pher[tours[k][s]][tours[k][s + 1]] += dep;
                pher[tours[k][s + 1]][tours[k][s]] += dep;
            }
        }
        if (it == 1 || it % 10 == 0) cout << "Iter " << it << " | Best Distance: " << bestLen << "\n";
    }

    cout << "\nBest Route: ";
    for (int i = 0; i < (int)bestTour.size(); i++)
        cout << (bestTour[i] == 0 ? "Warehouse" : "C" + to_string(bestTour[i]))
             << (i + 1 < (int)bestTour.size() ? " -> " : "\n");
    cout << "Minimum Distance: " << bestLen << "\n";
    return 0;
}
