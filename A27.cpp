// Problem 27: Manufacturing Production Scheduling using GA (5 Products, 3 Machines)
#include <bits/stdc++.h>
using namespace std;

const int PROD = 5, MACH = 3, POP = 40, GENS = 80;
int proc[PROD][MACH] = {{4,3,5}, {2,6,3}, {5,2,4}, {3,5,2}, {6,4,3}};

int makespan(vector<int>& seq) {
    int fin[PROD][MACH] = {0};
    for (int i = 0; i < PROD; i++) {
        int p = seq[i];
        for (int m = 0; m < MACH; m++) {
            int pj = (m > 0) ? fin[i][m - 1] : 0;
            int pm = (i > 0) ? fin[i - 1][m] : 0;
            fin[i][m] = max(pj, pm) + proc[p][m];
        }
    }
    return fin[PROD - 1][MACH - 1];
}

vector<int> orderCrossover(vector<int>& p1, vector<int>& p2) {
    int a = rand() % PROD, b = rand() % PROD;
    if (a > b) swap(a, b);
    vector<int> c(PROD, -1);
    bool used[PROD] = {false};
    for (int i = a; i <= b; i++) { c[i] = p1[i]; used[p1[i]] = true; }
    int idx = (b + 1) % PROD;
    for (int i = 0; i < PROD; i++) {
        int val = p2[(b + 1 + i) % PROD];
        if (!used[val]) { c[idx] = val; used[val] = true; idx = (idx + 1) % PROD; }
    }
    return c;
}

int main() {
    srand(42);
    vector<vector<int>> pop(POP, vector<int>(PROD));
    for (int i = 0; i < POP; i++) {
        for (int j = 0; j < PROD; j++) pop[i][j] = j;
        random_shuffle(pop[i].begin(), pop[i].end());
    }

    vector<int> best = pop[0];
    int bestMS = makespan(best);

    for (int g = 0; g < GENS; g++) {
        sort(pop.begin(), pop.end(), [](vector<int>& a, vector<int>& b) {
            return makespan(a) < makespan(b);
        });
        if (makespan(pop[0]) < bestMS) { bestMS = makespan(pop[0]); best = pop[0]; }
        vector<vector<int>> nextPop = {pop[0], pop[1]};
        while ((int)nextPop.size() < POP) {
            vector<int> c = orderCrossover(pop[rand() % (POP / 2)], pop[rand() % (POP / 2)]);
            if (rand() % 100 < 20) swap(c[rand() % PROD], c[rand() % PROD]);
            nextPop.push_back(c);
        }
        pop = nextPop;
    }

    cout << "Optimal Production Sequence: ";
    for (int p : best) cout << "P" << p + 1 << " ";
    cout << "\nMinimum Makespan: " << bestMS << " hours\n";
    return 0;
}
