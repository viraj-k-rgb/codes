// Problem 44: Feature Selection using Binary PSO (20 Features)
#include <bits/stdc++.h>
using namespace std;

const int FEAT = 20, SAMPLES = 60, SWARM = 25, ITERS = 40;
double X[SAMPLES][FEAT];
int y[SAMPLES];

double rand01() { return (double)rand() / RAND_MAX; }

double evalAcc(int mask[]) {
    int cnt = 0;
    for (int f = 0; f < FEAT; f++) cnt += mask[f];
    if (cnt == 0) return 0.0;
    int ok = 0;
    for (int i = 0; i < SAMPLES; i++) {
        double bestD = 1e18; int pred = 0;
        for (int j = 0; j < SAMPLES; j++) {
            if (i == j) continue;
            double d = 0;
            for (int f = 0; f < FEAT; f++)
                if (mask[f]) d += (X[i][f] - X[j][f]) * (X[i][f] - X[j][f]);
            if (d < bestD) { bestD = d; pred = y[j]; }
        }
        if (pred == y[i]) ok++;
    }
    return (double)ok / SAMPLES;
}

double fitness(int mask[]) {
    int cnt = 0;
    for (int f = 0; f < FEAT; f++) cnt += mask[f];
    return evalAcc(mask) - 0.01 * cnt;
}

int main() {
    srand(42);
    for (int i = 0; i < SAMPLES; i++) {
        double s = 0;
        for (int f = 0; f < FEAT; f++) {
            X[i][f] = 2.0 * rand01() - 1.0;
            if (f < 5) s += X[i][f] * (f % 2 == 0 ? 1.5 : -1.2);
        }
        y[i] = (s > 0) ? 1 : 0;
    }

    int allMask[FEAT]; fill(allMask, allMask + FEAT, 1);
    double allAcc = evalAcc(allMask);

    int pos[SWARM][FEAT], pBest[SWARM][FEAT], gBest[FEAT];
    double vel[SWARM][FEAT] = {0}, pBestVal[SWARM], gBestVal = -1e9;

    for (int i = 0; i < SWARM; i++) {
        for (int f = 0; f < FEAT; f++) { pos[i][f] = rand() % 2; pBest[i][f] = pos[i][f]; }
        pBestVal[i] = fitness(pos[i]);
        if (pBestVal[i] > gBestVal) {
            gBestVal = pBestVal[i];
            for (int f = 0; f < FEAT; f++) gBest[f] = pos[i][f];
        }
    }

    for (int it = 0; it < ITERS; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int f = 0; f < FEAT; f++) {
                vel[i][f] = 0.7 * vel[i][f] + 1.5 * rand01() * (pBest[i][f] - pos[i][f])
                                            + 1.5 * rand01() * (gBest[f] - pos[i][f]);
                double sig = 1.0 / (1.0 + exp(-vel[i][f]));
                pos[i][f] = (rand01() < sig) ? 1 : 0;
            }
            double val = fitness(pos[i]);
            if (val > pBestVal[i]) { pBestVal[i] = val; for (int f = 0; f < FEAT; f++) pBest[i][f] = pos[i][f]; }
            if (val > gBestVal) { gBestVal = val; for (int f = 0; f < FEAT; f++) gBest[f] = pos[i][f]; }
        }
    }

    int cnt = 0;
    for (int f = 0; f < FEAT; f++) cnt += gBest[f];
    cout << "All 20 Features Accuracy: " << allAcc * 100 << "%\n";
    cout << "Selected " << cnt << " Features Accuracy: " << evalAcc(gBest) * 100 << "%\n";
    return 0;
}
