// Problem 54: Municipal Water Pipeline Network using ACO
#include <bits/stdc++.h>
using namespace std;

const int N = 6, ANTS = 20, ITERS = 35;
string nodes[N] = {"Reservoir", "Zone1", "Zone2", "Zone3", "Zone4", "Zone5"};
int costM[N][N] = {0};
double pher[N][N];

struct Edge { int u, v, cost; };
double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) pher[i][j] = 1.0;
    int pipes[9][3] = {{0,1,10},{0,2,14},{1,2,6},{1,3,12},{2,3,8},{2,4,15},{3,4,7},{3,5,11},{4,5,5}};
    for (int i = 0; i < 9; i++) costM[pipes[i][0]][pipes[i][1]] = costM[pipes[i][1]][pipes[i][0]] = pipes[i][2];

    vector<Edge> bestNet;
    int bestCost = 1e9;

    for (int it = 0; it < ITERS; it++) {
        vector<vector<Edge>> nets(ANTS);
        vector<int> netCosts(ANTS, 1e9);
        for (int k = 0; k < ANTS; k++) {
            bool inTree[N] = {false};
            inTree[0] = true;
            int cnt = 1, tot = 0;
            vector<Edge> edges;
            while (cnt < N) {
                vector<Edge> cands;
                vector<double> w;
                double sum = 0;
                for (int u = 0; u < N; u++) if (inTree[u]) {
                    for (int v = 0; v < N; v++) if (!inTree[v] && costM[u][v] > 0) {
                        double wt = pher[u][v] / (costM[u][v] * costM[u][v]);
                        cands.push_back({u, v, costM[u][v]}); w.push_back(wt); sum += wt;
                    }
                }
                if (cands.empty()) break;
                double pick = rand01() * sum, acc = 0;
                int idx = cands.size() - 1;
                for (int i = 0; i < (int)cands.size(); i++) { acc += w[i]; if (acc >= pick) { idx = i; break; } }
                Edge e = cands[idx];
                inTree[e.v] = true; cnt++; tot += e.cost; edges.push_back(e);
            }
            if (cnt == N) {
                nets[k] = edges; netCosts[k] = tot;
                if (tot < bestCost) { bestCost = tot; bestNet = edges; }
            }
        }
        for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) pher[i][j] *= 0.6;
        for (int k = 0; k < ANTS; k++) if (netCosts[k] < 1e8) {
            double dep = 100.0 / netCosts[k];
            for (Edge e : nets[k]) { pher[e.u][e.v] += dep; pher[e.v][e.u] += dep; }
        }
    }

    cout << "Optimized Pipeline Network:\n";
    for (Edge e : bestNet) cout << "  " << nodes[e.u] << " -- " << nodes[e.v] << " ($" << e.cost << "k)\n";
    cout << "Total Installation Cost: $" << bestCost << "k\n";
    return 0;
}
