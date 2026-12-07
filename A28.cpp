// Problem 28: Cloud VM Task Allocation using GA (10 VMs, 20 Tasks)
#include <bits/stdc++.h>
using namespace std;

const int VM = 10, TASK = 20, POP = 50, GENS = 120;
int taskCPU[TASK], taskMem[TASK];

double evalImbalance(vector<int>& alloc) {
    int cpu[VM] = {0}, mem[VM] = {0};
    for (int t = 0; t < TASK; t++) {
        cpu[alloc[t]] += taskCPU[t];
        mem[alloc[t]] += taskMem[t];
    }
    double mC = 0, mM = 0, pen = 0;
    for (int v = 0; v < VM; v++) {
        mC += cpu[v]; mM += mem[v];
        if (cpu[v] > 100) pen += (cpu[v] - 100) * 20.0;
        if (mem[v] > 100) pen += (mem[v] - 100) * 20.0;
    }
    mC /= VM; mM /= VM;
    double var = 0;
    for (int v = 0; v < VM; v++)
        var += (cpu[v] - mC) * (cpu[v] - mC) + (mem[v] - mM) * (mem[v] - mM);
    return sqrt(var / VM) + pen;
}

int main() {
    srand(42);
    for (int i = 0; i < TASK; i++) {
        taskCPU[i] = 10 + rand() % 25;
        taskMem[i] = 10 + rand() % 25;
    }

    vector<vector<int>> pop(POP, vector<int>(TASK));
    for (int i = 0; i < POP; i++)
        for (int t = 0; t < TASK; t++) pop[i][t] = rand() % VM;

    double initScore = evalImbalance(pop[0]);
    vector<int> best = pop[0];
    double bestScore = initScore;

    for (int g = 0; g < GENS; g++) {
        sort(pop.begin(), pop.end(), [](vector<int>& a, vector<int>& b) {
            return evalImbalance(a) < evalImbalance(b);
        });
        if (evalImbalance(pop[0]) < bestScore) { bestScore = evalImbalance(pop[0]); best = pop[0]; }
        vector<vector<int>> nextPop = {pop[0], pop[1]};
        while ((int)nextPop.size() < POP) {
            vector<int>& p1 = pop[rand() % (POP / 2)];
            vector<int>& p2 = pop[rand() % (POP / 2)];
            vector<int> child(TASK);
            int cut = rand() % TASK;
            for (int i = 0; i < TASK; i++) child[i] = (i < cut) ? p1[i] : p2[i];
            if (rand() % 100 < 25) child[rand() % TASK] = rand() % VM;
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "Initial Imbalance  : " << initScore << "\n";
    cout << "Optimized Imbalance: " << bestScore << "\n";
    return 0;
}
