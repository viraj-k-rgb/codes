// Problem 40: Manufacturing Production Allocation using PSO
#include <bits/stdc++.h>
using namespace std;

const int PROD = 6, MACH = 3, SWARM = 30, ITERS = 80;
double procTime[PROD] = {4, 6, 5, 3, 7, 4.5};
double machCap[MACH] = {12, 12, 12}, machRate[MACH] = {10, 12, 9};

double randD(double a, double b) { return a + (b - a) * ((double)rand() / RAND_MAX); }

double eval(double p[]) {
    double load[MACH] = {0}, cost = 0;
    for (int i = 0; i < PROD; i++) {
        int m = max(0, min(MACH - 1, (int)round(p[i])));
        load[m] += procTime[i];
        cost += procTime[i] * machRate[m];
    }
    double ms = max(load[0], max(load[1], load[2]));
    double pen = 0;
    for (int m = 0; m < MACH; m++) if (load[m] > machCap[m]) pen += (load[m] - machCap[m]) * 100.0;
    return cost + ms * 5.0 + pen;
}

int main() {
    srand(42);
    double pos[SWARM][PROD], vel[SWARM][PROD], pBest[SWARM][PROD], pBestVal[SWARM];
    double gBest[PROD], gBestVal = 1e18;

    for (int i = 0; i < SWARM; i++) {
        for (int d = 0; d < PROD; d++) {
            pos[i][d] = randD(0, MACH - 1);
            vel[i][d] = randD(-0.5, 0.5);
            pBest[i][d] = pos[i][d];
        }
        pBestVal[i] = eval(pos[i]);
        if (pBestVal[i] < gBestVal) {
            gBestVal = pBestVal[i];
            for (int d = 0; d < PROD; d++) gBest[d] = pos[i][d];
        }
    }

    for (int it = 0; it < ITERS; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int d = 0; d < PROD; d++) {
                vel[i][d] = 0.7 * vel[i][d] + 1.5 * randD(0, 1) * (pBest[i][d] - pos[i][d])
                                            + 1.5 * randD(0, 1) * (gBest[d] - pos[i][d]);
                pos[i][d] = max(0.0, min((double)(MACH - 1), pos[i][d] + vel[i][d]));
            }
            double val = eval(pos[i]);
            if (val < pBestVal[i]) { pBestVal[i] = val; for (int d = 0; d < PROD; d++) pBest[i][d] = pos[i][d]; }
            if (val < gBestVal) { gBestVal = val; for (int d = 0; d < PROD; d++) gBest[d] = pos[i][d]; }
        }
    }

    cout << "Optimized Production Allocation:\n";
    for (int i = 0; i < PROD; i++)
        cout << "  Product " << i + 1 << " -> Machine " << (int)round(gBest[i]) + 1 << "\n";
    cout << "Objective Value: " << gBestVal << "\n";
    return 0;
}
