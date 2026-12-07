// Problem 45: Network Routing Optimization using PSO (10 Routers)
#include <bits/stdc++.h>
using namespace std;

const int N = 10, SRC = 0, DST = 9, SWARM = 30, ITERS = 50;
double linkCost[N][N] = {0};

double randD(double a, double b) { return a + (b - a) * ((double)rand() / RAND_MAX); }

vector<int> decodePath(double prio[], double& totalCost) {
    vector<int> path = {SRC};
    bool vis[N] = {false};
    vis[SRC] = true;
    int cur = SRC;
    totalCost = 0;
    while (cur != DST) {
        int nxt = -1;
        double bestP = -1e9;
        for (int v = 0; v < N; v++) {
            if (linkCost[cur][v] > 0 && !vis[v] && prio[v] > bestP) {
                bestP = prio[v]; nxt = v;
            }
        }
        if (nxt == -1) { totalCost = 1e9; return {}; }
        totalCost += linkCost[cur][nxt];
        cur = nxt;
        vis[cur] = true;
        path.push_back(cur);
    }
    return path;
}

int main() {
    srand(42);
    double edges[15][4] = {
        {0,1,4,2},{0,2,2,1},{1,3,5,3},{1,4,10,4},{2,3,3,2},{2,5,8,3},{3,4,2,1},{3,6,6,2},
        {4,7,4,2},{5,6,3,1},{5,8,5,2},{6,7,2,1},{6,9,7,3},{7,9,3,1},{8,9,4,2}
    };
    for (int i = 0; i < 15; i++) {
        int u = edges[i][0], v = edges[i][1];
        linkCost[u][v] = linkCost[v][u] = edges[i][2] + 0.5 * edges[i][3];
    }

    double pos[SWARM][N], vel[SWARM][N], pBest[SWARM][N], pBestVal[SWARM];
    double gBest[N], gBestVal = 1e9;

    for (int i = 0; i < SWARM; i++) {
        for (int d = 0; d < N; d++) { pos[i][d] = randD(0, 10); vel[i][d] = randD(-1, 1); pBest[i][d] = pos[i][d]; }
        double c; decodePath(pos[i], c);
        pBestVal[i] = c;
        if (c < gBestVal) { gBestVal = c; for (int d = 0; d < N; d++) gBest[d] = pos[i][d]; }
    }

    for (int it = 0; it < ITERS; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int d = 0; d < N; d++) {
                vel[i][d] = 0.7 * vel[i][d] + 1.5 * randD(0, 1) * (pBest[i][d] - pos[i][d])
                                            + 1.5 * randD(0, 1) * (gBest[d] - pos[i][d]);
                pos[i][d] = max(0.0, min(10.0, pos[i][d] + vel[i][d]));
            }
            double c; decodePath(pos[i], c);
            if (c < pBestVal[i]) { pBestVal[i] = c; for (int d = 0; d < N; d++) pBest[i][d] = pos[i][d]; }
            if (c < gBestVal) { gBestVal = c; for (int d = 0; d < N; d++) gBest[d] = pos[i][d]; }
        }
    }

    double fc;
    vector<int> path = decodePath(gBest, fc);
    cout << "Optimal Routing Path: ";
    for (int i = 0; i < (int)path.size(); i++)
        cout << "R" << path[i] << (i + 1 < (int)path.size() ? " -> " : "\n");
    cout << "Minimum Cost: " << fc << "\n";
    return 0;
}
