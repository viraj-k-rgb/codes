// Problem 39: Economic Load Dispatch using PSO (5 Generators)
#include <bits/stdc++.h>
using namespace std;

const int N = 5, SWARM = 35, ITERS = 120;
double pmin[N] = {10, 20, 15, 25, 10}, pmax[N] = {80, 100, 70, 120, 60};
double ca[N] = {100, 120, 80, 150, 90}, cb[N] = {12.0, 10.5, 13.0, 9.5, 11.0}, cc[N] = {0.05, 0.04, 0.06, 0.03, 0.05};
double DEMAND = 280.0;

double randD(double a, double b) { return a + (b - a) * ((double)rand() / RAND_MAX); }

double fitness(double P[]) {
    double cost = 0, sum = 0;
    for (int i = 0; i < N; i++) { cost += ca[i] + cb[i] * P[i] + cc[i] * P[i] * P[i]; sum += P[i]; }
    return cost + abs(sum - DEMAND) * 100.0;
}

int main() {
    srand(42);
    double pos[SWARM][N], vel[SWARM][N], pBest[SWARM][N], pBestVal[SWARM];
    double gBest[N], gBestVal = 1e18;

    for (int i = 0; i < SWARM; i++) {
        for (int d = 0; d < N; d++) {
            pos[i][d] = randD(pmin[d], pmax[d]);
            vel[i][d] = randD(-3, 3);
            pBest[i][d] = pos[i][d];
        }
        pBestVal[i] = fitness(pos[i]);
        if (pBestVal[i] < gBestVal) {
            gBestVal = pBestVal[i];
            for (int d = 0; d < N; d++) gBest[d] = pos[i][d];
        }
    }

    for (int it = 0; it < ITERS; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int d = 0; d < N; d++) {
                vel[i][d] = 0.7 * vel[i][d] + 1.5 * randD(0, 1) * (pBest[i][d] - pos[i][d])
                                            + 1.5 * randD(0, 1) * (gBest[d] - pos[i][d]);
                pos[i][d] = max(pmin[d], min(pmax[d], pos[i][d] + vel[i][d]));
            }
            double val = fitness(pos[i]);
            if (val < pBestVal[i]) { pBestVal[i] = val; for (int d = 0; d < N; d++) pBest[i][d] = pos[i][d]; }
            if (val < gBestVal) { gBestVal = val; for (int d = 0; d < N; d++) gBest[d] = pos[i][d]; }
        }
    }

    double totP = 0, cost = 0;
    for (int i = 0; i < N; i++) {
        totP += gBest[i];
        cost += ca[i] + cb[i] * gBest[i] + cc[i] * gBest[i] * gBest[i];
        cout << "Generator " << i + 1 << ": " << gBest[i] << " MW\n";
    }
    cout << "Total Power: " << totP << " MW | Total Cost: $" << cost << "\n";
    return 0;
}
