// Problem 41: Municipal Water Distribution using PSO (5 Residential Areas)
#include <bits/stdc++.h>
using namespace std;

const int AREAS = 5, SWARM = 30, ITERS = 80;
double demand[AREAS] = {120, 150, 100, 180, 140};
double cap[AREAS] = {200, 220, 180, 250, 200};
double coeff[AREAS] = {0.8, 1.1, 0.9, 1.3, 1.0};

double randD(double a, double b) { return a + (b - a) * ((double)rand() / RAND_MAX); }

double eval(double flow[]) {
    double energy = 0, pen = 0;
    for (int i = 0; i < AREAS; i++) {
        energy += coeff[i] * flow[i] * flow[i] * 0.01;
        if (flow[i] < demand[i]) pen += (demand[i] - flow[i]) * 50.0;
        if (flow[i] > cap[i]) pen += (flow[i] - cap[i]) * 50.0;
    }
    return energy + pen;
}

int main() {
    srand(42);
    double pos[SWARM][AREAS], vel[SWARM][AREAS], pBest[SWARM][AREAS], pBestVal[SWARM];
    double gBest[AREAS], gBestVal = 1e18;

    for (int i = 0; i < SWARM; i++) {
        for (int d = 0; d < AREAS; d++) {
            pos[i][d] = randD(demand[d], cap[d]);
            vel[i][d] = randD(-5, 5);
            pBest[i][d] = pos[i][d];
        }
        pBestVal[i] = eval(pos[i]);
        if (pBestVal[i] < gBestVal) {
            gBestVal = pBestVal[i];
            for (int d = 0; d < AREAS; d++) gBest[d] = pos[i][d];
        }
    }

    for (int it = 0; it < ITERS; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int d = 0; d < AREAS; d++) {
                vel[i][d] = 0.7 * vel[i][d] + 1.5 * randD(0, 1) * (pBest[i][d] - pos[i][d])
                                            + 1.5 * randD(0, 1) * (gBest[d] - pos[i][d]);
                pos[i][d] = max(0.0, min(cap[d], pos[i][d] + vel[i][d]));
            }
            double val = eval(pos[i]);
            if (val < pBestVal[i]) { pBestVal[i] = val; for (int d = 0; d < AREAS; d++) pBest[i][d] = pos[i][d]; }
            if (val < gBestVal) { gBestVal = val; for (int d = 0; d < AREAS; d++) gBest[d] = pos[i][d]; }
        }
    }

    cout << "Optimized Water Distribution:\n";
    for (int i = 0; i < AREAS; i++) cout << "  Area " << i + 1 << ": " << gBest[i] << " kL\n";
    cout << "Minimum Pumping Energy: " << gBestVal << " kWh\n";
    return 0;
}
