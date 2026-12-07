// Problem 30: Economic Load Dispatch using GA (5 Generators)
#include <bits/stdc++.h>
using namespace std;

const int N = 5, POP = 50, GENS = 120;
double pmin[N] = {10, 20, 15, 25, 10};
double pmax[N] = {80, 100, 70, 120, 60};
double ca[N] = {100, 120, 80, 150, 90};
double cb[N] = {12.0, 10.5, 13.0, 9.5, 11.0};
double cc[N] = {0.05, 0.04, 0.06, 0.03, 0.05};
double DEMAND = 280.0;

double evalCost(vector<double>& P) {
    double cost = 0, sum = 0;
    for (int i = 0; i < N; i++) {
        cost += ca[i] + cb[i] * P[i] + cc[i] * P[i] * P[i];
        sum += P[i];
    }
    return cost + abs(sum - DEMAND) * 100.0;
}

double randD(double a, double b) { return a + (b - a) * ((double)rand() / RAND_MAX); }

int main() {
    srand(42);
    vector<vector<double>> pop(POP, vector<double>(N));
    for (int i = 0; i < POP; i++)
        for (int j = 0; j < N; j++) pop[i][j] = randD(pmin[j], pmax[j]);

    vector<double> best = pop[0];
    double bestFit = evalCost(best);

    for (int g = 0; g < GENS; g++) {
        sort(pop.begin(), pop.end(), [](vector<double>& a, vector<double>& b) {
            return evalCost(a) < evalCost(b);
        });
        if (evalCost(pop[0]) < bestFit) { bestFit = evalCost(pop[0]); best = pop[0]; }
        vector<vector<double>> nextPop = {pop[0], pop[1]};
        while ((int)nextPop.size() < POP) {
            vector<double>& p1 = pop[rand() % (POP / 2)];
            vector<double>& p2 = pop[rand() % (POP / 2)];
            vector<double> c(N);
            double a = randD(0, 1);
            for (int i = 0; i < N; i++) {
                c[i] = a * p1[i] + (1 - a) * p2[i];
                if (rand() % 100 < 25) c[i] += randD(-8, 8);
                c[i] = max(pmin[i], min(pmax[i], c[i]));
            }
            nextPop.push_back(c);
        }
        pop = nextPop;
    }

    double totP = 0, cost = 0;
    for (int i = 0; i < N; i++) {
        totP += best[i];
        cost += ca[i] + cb[i] * best[i] + cc[i] * best[i] * best[i];
        cout << "Generator " << i + 1 << ": " << best[i] << " MW\n";
    }
    cout << "Total Power: " << totP << " MW | Total Cost: $" << cost << "\n";
    return 0;
}
