// Problem 23: Delivery Route TSP using Genetic Algorithm (10 Customers + Warehouse)
#include <bits/stdc++.h>
using namespace std;

const int CUST = 10, POP = 50, GENS = 120;
double px[11] = {50, 10, 25, 80, 90, 40, 65, 15, 85, 30, 70};
double py[11] = {50, 20, 75, 15, 85, 10, 90, 55, 45, 35, 60};

double dist(int a, int b) {
    return hypot(px[a] - px[b], py[a] - py[b]);
}

double routeDist(vector<int>& tour) {
    double d = dist(0, tour[0]);
    for (int i = 0; i + 1 < CUST; i++) d += dist(tour[i], tour[i + 1]);
    d += dist(tour[CUST - 1], 0);
    return d;
}

vector<int> orderCrossover(vector<int>& p1, vector<int>& p2) {
    int a = rand() % CUST, b = rand() % CUST;
    if (a > b) swap(a, b);
    vector<int> child(CUST, -1);
    bool used[11] = {false};
    for (int i = a; i <= b; i++) {
        child[i] = p1[i];
        used[p1[i]] = true;
    }
    int idx = (b + 1) % CUST;
    for (int i = 0; i < CUST; i++) {
        int val = p2[(b + 1 + i) % CUST];
        if (!used[val]) {
            child[idx] = val;
            used[val] = true;
            idx = (idx + 1) % CUST;
        }
    }
    return child;
}

int main() {
    srand(42);
    vector<vector<int>> pop(POP, vector<int>(CUST));
    for (int i = 0; i < POP; i++) {
        for (int j = 0; j < CUST; j++) pop[i][j] = j + 1;
        random_shuffle(pop[i].begin(), pop[i].end());
    }

    vector<int> best = pop[0];
    double bestD = routeDist(best);

    for (int g = 1; g <= GENS; g++) {
        sort(pop.begin(), pop.end(), [](vector<int>& a, vector<int>& b) {
            return routeDist(a) < routeDist(b);
        });
        if (routeDist(pop[0]) < bestD) { bestD = routeDist(pop[0]); best = pop[0]; }
        if (g == 1 || g % 30 == 0) cout << "Gen " << g << " | Best Distance: " << bestD << "\n";

        vector<vector<int>> nextPop = {pop[0], pop[1]};
        while ((int)nextPop.size() < POP) {
            vector<int> c = orderCrossover(pop[rand() % (POP / 2)], pop[rand() % (POP / 2)]);
            if (rand() % 100 < 20) swap(c[rand() % CUST], c[rand() % CUST]);
            nextPop.push_back(c);
        }
        pop = nextPop;
    }

    cout << "\nBest Route: Warehouse -> ";
    for (int c : best) cout << "C" << c << " -> ";
    cout << "Warehouse\nMinimum Distance: " << bestD << "\n";
    return 0;
}
