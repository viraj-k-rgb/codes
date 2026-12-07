// Problem 43: Neural Network Hyperparameter Optimization using PSO
#include <bits/stdc++.h>
using namespace std;

const int DIM = 4, SWARM = 25, ITERS = 50;
double lo[DIM] = {0.0005, 8, 8, 1};
double hi[DIM] = {0.1, 64, 64, 4};

double randD(double a, double b) { return a + (b - a) * ((double)rand() / RAND_MAX); }

double evalNN(double p[]) {
    double a = -pow(log10(p[0]) - log10(0.01), 2) * 0.12;
    double b = -pow((p[1] - 32.0) / 16.0, 2) * 0.025;
    double c = -pow((p[2] - 32.0) / 16.0, 2) * 0.015;
    double d = -pow(round(p[3]) - 2.0, 2) * 0.03;
    return max(0.5, min(0.99, 0.95 + a + b + c + d));
}

int main() {
    srand(42);
    double pos[SWARM][DIM], vel[SWARM][DIM], pBest[SWARM][DIM], pBestVal[SWARM];
    double gBest[DIM], gBestVal = -1;

    for (int i = 0; i < SWARM; i++) {
        for (int d = 0; d < DIM; d++) {
            pos[i][d] = randD(lo[d], hi[d]);
            vel[i][d] = randD(-1, 1) * (hi[d] - lo[d]) * 0.05;
            pBest[i][d] = pos[i][d];
        }
        pBestVal[i] = evalNN(pos[i]);
        if (pBestVal[i] > gBestVal) {
            gBestVal = pBestVal[i];
            for (int d = 0; d < DIM; d++) gBest[d] = pos[i][d];
        }
    }

    double base[DIM] = {0.05, 16, 64, 4};
    cout << "Before PSO Accuracy: " << evalNN(base) * 100 << "%\n";

    for (int it = 0; it < ITERS; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int d = 0; d < DIM; d++) {
                vel[i][d] = 0.7 * vel[i][d] + 1.5 * randD(0, 1) * (pBest[i][d] - pos[i][d])
                                            + 1.5 * randD(0, 1) * (gBest[d] - pos[i][d]);
                pos[i][d] = max(lo[d], min(hi[d], pos[i][d] + vel[i][d]));
            }
            double val = evalNN(pos[i]);
            if (val > pBestVal[i]) { pBestVal[i] = val; for (int d = 0; d < DIM; d++) pBest[i][d] = pos[i][d]; }
            if (val > gBestVal) { gBestVal = val; for (int d = 0; d < DIM; d++) gBest[d] = pos[i][d]; }
        }
    }

    cout << "After PSO Accuracy : " << gBestVal * 100 << "%\n";
    cout << "Best Hyperparameters: LR=" << gBest[0] << ", Neurons=" << (int)round(gBest[1])
         << ", Batch=" << (int)round(gBest[2]) << ", Layers=" << (int)round(gBest[3]) << "\n";
    return 0;
}
