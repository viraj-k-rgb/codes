// Problem 33: Neural Network Hyperparameter Optimization using GA
#include <bits/stdc++.h>
using namespace std;

struct HP { double lr; int layers, neurons, batch; };

double evalNN(HP h) {
    double a = -pow(log10(h.lr) - log10(0.01), 2) * 0.12;
    double b = -pow(h.layers - 2, 2) * 0.03;
    double c = -pow((h.neurons - 32) / 16.0, 2) * 0.025;
    double d = -pow((h.batch - 32) / 16.0, 2) * 0.015;
    return max(0.5, min(0.99, 0.95 + a + b + c + d));
}

double randD(double a, double b) { return a + (b - a) * ((double)rand() / RAND_MAX); }

int main() {
    srand(42);
    const int POP = 30, GENS = 40;
    vector<HP> pop(POP);
    for (int i = 0; i < POP; i++)
        pop[i] = {randD(0.0005, 0.1), 1 + rand() % 4, 8 + rand() % 57, 8 + rand() % 57};

    HP best = pop[0];
    double bestAcc = evalNN(best);

    for (int g = 1; g <= GENS; g++) {
        sort(pop.begin(), pop.end(), [](HP a, HP b) { return evalNN(a) > evalNN(b); });
        if (evalNN(pop[0]) > bestAcc) { bestAcc = evalNN(pop[0]); best = pop[0]; }
        if (g == 1 || g % 10 == 0) cout << "Gen " << g << " | Best Accuracy: " << bestAcc * 100 << "%\n";

        vector<HP> nextPop = {pop[0], pop[1]};
        while ((int)nextPop.size() < POP) {
            HP p1 = pop[rand() % (POP / 2)], p2 = pop[rand() % (POP / 2)];
            HP c = {(rand() % 2 ? p1.lr : p2.lr), (rand() % 2 ? p1.layers : p2.layers),
                    (p1.neurons + p2.neurons) / 2, (p1.batch + p2.batch) / 2};
            if (rand() % 100 < 20) c.lr = randD(0.0005, 0.1);
            if (rand() % 100 < 20) c.layers = 1 + rand() % 4;
            if (rand() % 100 < 20) c.neurons = 8 + rand() % 57;
            if (rand() % 100 < 20) c.batch = 8 + rand() % 57;
            nextPop.push_back(c);
        }
        pop = nextPop;
    }

    cout << "\nBest Hyperparameters: LR=" << best.lr << ", Layers=" << best.layers
         << ", Neurons=" << best.neurons << ", Batch=" << best.batch
         << " | Acc=" << bestAcc * 100 << "%\n";
    return 0;
}
