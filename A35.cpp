// Problem 35: Traffic Signal Green Duration Optimization using PSO (4 Signals)
#include <bits/stdc++.h>
using namespace std;

const int DIM = 4, SWARM = 30, ITERS = 80;
double MIN_G = 15, MAX_G = 60, CYCLE = 120;
double vol[DIM] = {45, 30, 60, 25};

double randD(double a, double b) { return a + (b - a) * ((double)rand() / RAND_MAX); }

double fitness(double g[]) {
    double totW = 0, totV = 0;
    for (int i = 0; i < DIM; i++) {
        double red = max(0.0, CYCLE - g[i]);
        double w = (red * red) / (2.0 * CYCLE) + (vol[i] / g[i]) * 2.5;
        totW += w * vol[i];
        totV += vol[i];
    }
    return totW / totV;
}

int main() {
    srand(42);
    double pos[SWARM][DIM], vel[SWARM][DIM], pBest[SWARM][DIM], pBestVal[SWARM];
    double gBest[DIM], gBestVal = 1e18;

    for (int i = 0; i < SWARM; i++) {
        for (int d = 0; d < DIM; d++) {
            pos[i][d] = randD(MIN_G, MAX_G);
            vel[i][d] = randD(-5, 5);
            pBest[i][d] = pos[i][d];
        }
        pBestVal[i] = fitness(pos[i]);
        if (pBestVal[i] < gBestVal) {
            gBestVal = pBestVal[i];
            for (int d = 0; d < DIM; d++) gBest[d] = pos[i][d];
        }
    }

    for (int it = 1; it <= ITERS; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int d = 0; d < DIM; d++) {
                vel[i][d] = 0.7 * vel[i][d] + 1.5 * randD(0, 1) * (pBest[i][d] - pos[i][d])
                                            + 1.5 * randD(0, 1) * (gBest[d] - pos[i][d]);
                pos[i][d] = max(MIN_G, min(MAX_G, pos[i][d] + vel[i][d]));
            }
            double val = fitness(pos[i]);
            if (val < pBestVal[i]) {
                pBestVal[i] = val;
                for (int d = 0; d < DIM; d++) pBest[i][d] = pos[i][d];
            }
            if (val < gBestVal) {
                gBestVal = val;
                for (int d = 0; d < DIM; d++) gBest[d] = pos[i][d];
            }
        }
        if (it == 1 || it % 20 == 0) cout << "Iter " << it << " | Best Avg Wait: " << gBestVal << " s\n";
    }

    cout << "\nOptimized Signal Timings: ";
    for (int d = 0; d < DIM; d++) cout << gBest[d] << "s ";
    cout << "\n";
    return 0;
}
