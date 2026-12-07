// Problem 26: Electric Vehicle Fleet Delivery using GA (10 EVs, 30 Customers)
#include <bits/stdc++.h>
using namespace std;

const int EV = 10, CUST = 30, POP = 50, GENS = 120;
double BAT_CAP = 100.0;
double custE[CUST];

double evalCost(vector<int>& assign) {
    double used[EV] = {0}, total = 0;
    for (int c = 0; c < CUST; c++) {
        int v = assign[c];
        used[v] += custE[c];
        total += custE[c] * (1.0 + 0.05 * v);
    }
    double pen = 0;
    for (int v = 0; v < EV; v++)
        if (used[v] > BAT_CAP) pen += (used[v] - BAT_CAP) * 50.0;
    return total + pen;
}

int main() {
    srand(42);
    for (int c = 0; c < CUST; c++) custE[c] = 8.0 + (rand() % 15);

    vector<vector<int>> pop(POP, vector<int>(CUST));
    for (int i = 0; i < POP; i++)
        for (int c = 0; c < CUST; c++) pop[i][c] = rand() % EV;

    vector<int> best = pop[0];
    double bestCost = evalCost(best);

    for (int g = 0; g < GENS; g++) {
        sort(pop.begin(), pop.end(), [](vector<int>& a, vector<int>& b) {
            return evalCost(a) < evalCost(b);
        });
        if (evalCost(pop[0]) < bestCost) { bestCost = evalCost(pop[0]); best = pop[0]; }

        vector<vector<int>> nextPop = {pop[0], pop[1]};
        while ((int)nextPop.size() < POP) {
            vector<int>& p1 = pop[rand() % (POP / 2)];
            vector<int>& p2 = pop[rand() % (POP / 2)];
            vector<int> child(CUST);
            int cut = rand() % CUST;
            for (int i = 0; i < CUST; i++) child[i] = (i < cut) ? p1[i] : p2[i];
            if (rand() % 100 < 25) child[rand() % CUST] = rand() % EV;
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "EV Fleet Allocation (GA):\n";
    for (int v = 0; v < EV; v++) {
        double used = 0;
        cout << "  EV " << v + 1 << ": ";
        for (int c = 0; c < CUST; c++) if (best[c] == v) { cout << "C" << c + 1 << " "; used += custE[c]; }
        cout << "(Energy: " << used << "/" << BAT_CAP << ")\n";
    }
    cout << "Total Energy Cost: " << bestCost << "\n";
    return 0;
}
