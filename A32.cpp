// Problem 32: Feature Selection using GA (20 Binary Features)
#include <bits/stdc++.h>
using namespace std;

const int FEAT = 20, SAMPLES = 60, POP = 30, GENS = 40;
double X[SAMPLES][FEAT];
int y[SAMPLES];

double evalAccuracy(vector<int>& mask) {
    int cnt = 0;
    for (int b : mask) cnt += b;
    if (cnt == 0) return 0.0;
    int ok = 0;
    for (int i = 0; i < SAMPLES; i++) {
        double bestD = 1e18;
        int pred = 0;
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

double fitness(vector<int>& mask) {
    int cnt = 0;
    for (int b : mask) cnt += b;
    return evalAccuracy(mask) - 0.01 * cnt;
}

int main() {
    srand(42);
    for (int i = 0; i < SAMPLES; i++) {
        double s = 0;
        for (int f = 0; f < FEAT; f++) {
            X[i][f] = 2.0 * rand() / RAND_MAX - 1.0;
            if (f < 5) s += X[i][f] * (f % 2 == 0 ? 1.5 : -1.2);
        }
        y[i] = (s > 0) ? 1 : 0;
    }

    vector<int> allMask(FEAT, 1);
    double allAcc = evalAccuracy(allMask);

    vector<vector<int>> pop(POP, vector<int>(FEAT));
    for (int i = 0; i < POP; i++)
        for (int f = 0; f < FEAT; f++) pop[i][f] = rand() % 2;

    vector<int> best = pop[0];
    double bestFit = fitness(best);

    for (int g = 0; g < GENS; g++) {
        sort(pop.begin(), pop.end(), [](vector<int>& a, vector<int>& b) {
            return fitness(a) > fitness(b);
        });
        if (fitness(pop[0]) > bestFit) { bestFit = fitness(pop[0]); best = pop[0]; }
        vector<vector<int>> nextPop = {pop[0], pop[1]};
        while ((int)nextPop.size() < POP) {
            vector<int>& p1 = pop[rand() % (POP / 2)];
            vector<int>& p2 = pop[rand() % (POP / 2)];
            vector<int> c(FEAT);
            int cut = rand() % FEAT;
            for (int i = 0; i < FEAT; i++) {
                c[i] = (i < cut) ? p1[i] : p2[i];
                if (rand() % 100 < 5) c[i] ^= 1;
            }
            nextPop.push_back(c);
        }
        pop = nextPop;
    }

    int sel = 0;
    for (int b : best) sel += b;
    cout << "All 20 Features Accuracy: " << allAcc * 100 << "%\n";
    cout << "Selected " << sel << " Features Accuracy: " << evalAccuracy(best) * 100 << "%\n";
    cout << "Mask: ";
    for (int b : best) cout << b;
    cout << "\n";
    return 0;
}
