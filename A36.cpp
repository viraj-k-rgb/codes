// Problem 36: Electric Vehicle Fleet Delivery using PSO (10 EVs, 30 Customers)
#include <bits/stdc++.h>
using namespace std;

const int EV = 10, CUST = 30, SWARM = 35, ITERS = 100;
double BAT_CAP = 100.0;
double custE[CUST];

double randD(double a, double b) { return a + (b - a) * ((double)rand() / RAND_MAX); }

double eval(double p[]) {
    double used[EV] = {0}, total = 0;
    for (int c = 0; c < CUST; c++) {
        int v = max(0, min(EV - 1, (int)round(p[c])));
        used[v] += custE[c];
        total += custE[c] * (1.0 + 0.05 * v);
    }
    double pen = 0;
    for (int v = 0; v < EV; v++) if (used[v] > BAT_CAP) pen += (used[v] - BAT_CAP) * 50.0;
    return total + pen;
}

int main() {
    srand(42);
    for (int c = 0; c < CUST; c++) custE[c] = 8.0 + (rand() % 15);

    double pos[SWARM][CUST], vel[SWARM][CUST], pBest[SWARM][CUST], pBestVal[SWARM];
    double gBest[CUST], gBestVal = 1e18;

    for (int i = 0; i < SWARM; i++) {
        for (int c = 0; c < CUST; c++) {
            pos[i][c] = randD(0, EV - 1);
            vel[i][c] = randD(-1, 1);
            pBest[i][c] = pos[i][c];
        }
        pBestVal[i] = eval(pos[i]);
        if (pBestVal[i] < gBestVal) {
            gBestVal = pBestVal[i];
            for (int c = 0; c < CUST; c++) gBest[c] = pos[i][c];
        }
    }
    double initCost = eval(pos[0]);

    for (int it = 0; it < ITERS; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int c = 0; c < CUST; c++) {
                vel[i][c] = 0.7 * vel[i][c] + 1.5 * randD(0, 1) * (pBest[i][c] - pos[i][c])
                                            + 1.5 * randD(0, 1) * (gBest[c] - pos[i][c]);
                pos[i][c] = max(0.0, min((double)(EV - 1), pos[i][c] + vel[i][c]));
            }
            double val = eval(pos[i]);
            if (val < pBestVal[i]) { pBestVal[i] = val; for (int c = 0; c < CUST; c++) pBest[i][c] = pos[i][c]; }
            if (val < gBestVal) { gBestVal = val; for (int c = 0; c < CUST; c++) gBest[c] = pos[i][c]; }
        }
    }

    cout << "Initial Energy  : " << initCost << "\n";
    cout << "Optimized Energy: " << gBestVal << "\n";
    return 0;
}
