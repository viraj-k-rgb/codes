// Problem 55: Feature Selection using ACO (20 Features)
#include <bits/stdc++.h>
using namespace std;

const int FEAT = 20, SAMPLES = 60, ANTS = 15, ITERS = 30;
double X[SAMPLES][FEAT];
int y[SAMPLES];

double rand01() { return (double)rand() / RAND_MAX; }

double evalAcc(vector<int>& mask) {
    int cnt = 0; for (int b : mask) cnt += b;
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

    vector<int> allMask(FEAT, 1);
    double allAcc = evalAcc(allMask);
    double pher[FEAT]; fill(pher, pher + FEAT, 1.0);
    vector<int> bestMask(FEAT, 1);
    double bestFit = -1e9;

    for (int it = 0; it < ITERS; it++) {
        vector<vector<int>> masks(ANTS, vector<int>(FEAT, 0));
        double fits[ANTS];
        for (int k = 0; k < ANTS; k++) {
            int cnt = 0;
            for (int f = 0; f < FEAT; f++) {
                if (rand01() < pher[f] / (pher[f] + 1.0)) { masks[k][f] = 1; cnt++; }
            }
            if (cnt == 0) { masks[k][0] = 1; cnt = 1; }
            fits[k] = evalAcc(masks[k]) - 0.01 * cnt;
            if (fits[k] > bestFit) { bestFit = fits[k]; bestMask = masks[k]; }
        }
        for (int f = 0; f < FEAT; f++) pher[f] *= 0.7;
        for (int k = 0; k < ANTS; k++) if (fits[k] > 0) {
            for (int f = 0; f < FEAT; f++) if (masks[k][f]) pher[f] += fits[k];
        }
    }

    int sel = 0; for (int b : bestMask) sel += b;
    cout << "All 20 Features Accuracy: " << allAcc * 100 << "%\n";
    cout << "Selected " << sel << " Features Accuracy: " << evalAcc(bestMask) * 100 << "%\n";
    return 0;
}
