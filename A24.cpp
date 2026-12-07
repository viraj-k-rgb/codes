// Problem 24: Employee-Task Assignment using Genetic Algorithm (8 Employees, 8 Tasks)
#include <bits/stdc++.h>
using namespace std;

const int N = 8, POP = 40, GENS = 80;
int compat[N][N] = {
    {9,4,6,7,5,8,3,6}, {5,8,7,4,9,6,5,7}, {7,6,9,5,4,7,8,5}, {6,7,5,9,6,4,7,8},
    {8,5,4,6,9,7,6,5}, {4,9,6,8,5,9,4,7}, {7,5,8,6,7,5,9,6}, {6,8,7,5,8,6,7,9}
};

int fitness(vector<int>& c) {
    int s = 0;
    for (int i = 0; i < N; i++) s += compat[i][c[i]];
    return s;
}

vector<int> orderCrossover(vector<int>& p1, vector<int>& p2) {
    int a = rand() % N, b = rand() % N;
    if (a > b) swap(a, b);
    vector<int> c(N, -1);
    bool used[N] = {false};
    for (int i = a; i <= b; i++) { c[i] = p1[i]; used[p1[i]] = true; }
    int idx = (b + 1) % N;
    for (int i = 0; i < N; i++) {
        int val = p2[(b + 1 + i) % N];
        if (!used[val]) { c[idx] = val; used[val] = true; idx = (idx + 1) % N; }
    }
    return c;
}

int main() {
    srand(42);
    vector<vector<int>> pop(POP, vector<int>(N));
    for (int i = 0; i < POP; i++) {
        for (int j = 0; j < N; j++) pop[i][j] = j;
        random_shuffle(pop[i].begin(), pop[i].end());
    }

    vector<int> best = pop[0];
    int bestFit = fitness(best);

    for (int g = 0; g < GENS; g++) {
        sort(pop.begin(), pop.end(), [](vector<int>& a, vector<int>& b) {
            return fitness(a) > fitness(b);
        });
        if (fitness(pop[0]) > bestFit) { bestFit = fitness(pop[0]); best = pop[0]; }
        vector<vector<int>> nextPop = {pop[0], pop[1]};
        while ((int)nextPop.size() < POP) {
            vector<int> c = orderCrossover(pop[rand() % (POP / 2)], pop[rand() % (POP / 2)]);
            if (rand() % 100 < 20) swap(c[rand() % N], c[rand() % N]);
            nextPop.push_back(c);
        }
        pop = nextPop;
    }

    cout << "Optimal Employee-Task Assignment:\n";
    for (int i = 0; i < N; i++)
        cout << "  Employee " << i + 1 << " -> Task " << best[i] + 1 << "\n";
    cout << "Total Productivity Score: " << bestFit << "\n";
    return 0;
}
