// Problem 29: Traffic Signal Green Duration Optimization using GA (4 Signals)
#include <bits/stdc++.h>
using namespace std;

const int SIG = 4, POP = 40, GENS = 100;
double MIN_G = 15, MAX_G = 60, CYCLE = 120;
double vol[SIG] = {45, 30, 60, 25};

double avgWait(vector<double>& g) {
    double totW = 0, totV = 0;
    for (int i = 0; i < SIG; i++) {
        double red = max(0.0, CYCLE - g[i]);
        double w = (red * red) / (2.0 * CYCLE) + (vol[i] / g[i]) * 2.5;
        totW += w * vol[i];
        totV += vol[i];
    }
    return totW / totV;
}

double randDouble(double a, double b) {
    return a + (b - a) * ((double)rand() / RAND_MAX);
}

int main() {
    srand(42);
    vector<double> init = {30, 30, 30, 30};
    double initWait = avgWait(init);

    vector<vector<double>> pop(POP, vector<double>(SIG));
    for (int i = 0; i < POP; i++)
        for (int s = 0; s < SIG; s++) pop[i][s] = randDouble(MIN_G, MAX_G);

    vector<double> best = pop[0];
    double bestW = avgWait(best);

    for (int gen = 0; gen < GENS; gen++) {
        sort(pop.begin(), pop.end(), [](vector<double>& a, vector<double>& b) {
            return avgWait(a) < avgWait(b);
        });
        if (avgWait(pop[0]) < bestW) { bestW = avgWait(pop[0]); best = pop[0]; }

        vector<vector<double>> nextPop = {pop[0], pop[1]};
        while ((int)nextPop.size() < POP) {
            vector<double>& p1 = pop[rand() % (POP / 2)];
            vector<double>& p2 = pop[rand() % (POP / 2)];
            vector<double> c(SIG);
            double alpha = randDouble(0, 1);
            for (int i = 0; i < SIG; i++) {
                c[i] = alpha * p1[i] + (1 - alpha) * p2[i];
                if (rand() % 100 < 25) c[i] += randDouble(-5, 5);
                c[i] = max(MIN_G, min(MAX_G, c[i]));
            }
            nextPop.push_back(c);
        }
        pop = nextPop;
    }

    cout << "Initial Avg Wait (30s each): " << initWait << " s\n";
    cout << "Optimized Green Durations: ";
    for (int i = 0; i < SIG; i++) cout << best[i] << "s ";
    cout << "\nOptimized Avg Wait: " << bestW << " s\n";
    return 0;
}
