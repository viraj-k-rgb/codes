// Problem 37: Cloud VM Task Allocation using PSO (10 VMs, 20 Tasks)
#include <bits/stdc++.h>
using namespace std;

const int VM = 10, TASK = 20, SWARM = 35, ITERS = 100;
int tCPU[TASK], tMem[TASK];

double randD(double a, double b) { return a + (b - a) * ((double)rand() / RAND_MAX); }

double eval(double p[]) {
    int cpu[VM] = {0}, mem[VM] = {0};
    for (int t = 0; t < TASK; t++) {
        int v = max(0, min(VM - 1, (int)round(p[t])));
        cpu[v] += tCPU[t];
        mem[v] += tMem[t];
    }
    double mC = 0, mM = 0, pen = 0;
    for (int v = 0; v < VM; v++) {
        mC += cpu[v]; mM += mem[v];
        if (cpu[v] > 100) pen += (cpu[v] - 100) * 20.0;
        if (mem[v] > 100) pen += (mem[v] - 100) * 20.0;
    }
    mC /= VM; mM /= VM;
    double var = 0;
    for (int v = 0; v < VM; v++) var += (cpu[v] - mC) * (cpu[v] - mC) + (mem[v] - mM) * (mem[v] - mM);
    return sqrt(var / VM) + pen;
}

int main() {
    srand(42);
    for (int i = 0; i < TASK; i++) { tCPU[i] = 10 + rand() % 25; tMem[i] = 10 + rand() % 25; }

    double pos[SWARM][TASK], vel[SWARM][TASK], pBest[SWARM][TASK], pBestVal[SWARM];
    double gBest[TASK], gBestVal = 1e18;

    for (int i = 0; i < SWARM; i++) {
        for (int t = 0; t < TASK; t++) {
            pos[i][t] = randD(0, VM - 1);
            vel[i][t] = randD(-1, 1);
            pBest[i][t] = pos[i][t];
        }
        pBestVal[i] = eval(pos[i]);
        if (pBestVal[i] < gBestVal) {
            gBestVal = pBestVal[i];
            for (int t = 0; t < TASK; t++) gBest[t] = pos[i][t];
        }
    }
    double initImb = eval(pos[0]);

    for (int it = 0; it < ITERS; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int t = 0; t < TASK; t++) {
                vel[i][t] = 0.7 * vel[i][t] + 1.5 * randD(0, 1) * (pBest[i][t] - pos[i][t])
                                            + 1.5 * randD(0, 1) * (gBest[t] - pos[i][t]);
                pos[i][t] = max(0.0, min((double)(VM - 1), pos[i][t] + vel[i][t]));
            }
            double val = eval(pos[i]);
            if (val < pBestVal[i]) { pBestVal[i] = val; for (int t = 0; t < TASK; t++) pBest[i][t] = pos[i][t]; }
            if (val < gBestVal) { gBestVal = val; for (int t = 0; t < TASK; t++) gBest[t] = pos[i][t]; }
        }
    }

    cout << "Initial Imbalance  : " << initImb << "\n";
    cout << "Optimized Imbalance: " << gBestVal << "\n";
    return 0;
}
