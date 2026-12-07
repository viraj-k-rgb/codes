// Problem 34: Wireless Sensor Network Placement using GA
#include <bits/stdc++.h>
using namespace std;

const int MAX_S = 8, GRID = 20, POP = 35, GENS = 60;
double RADIUS = 5.0;
struct Sensor { double x, y; bool active; };

double coverage(vector<Sensor>& s, int& cnt) {
    cnt = 0;
    for (int i = 0; i < MAX_S; i++) if (s[i].active) cnt++;
    int cov = 0;
    for (int gx = 0; gx < GRID; gx++) {
        for (int gy = 0; gy < GRID; gy++) {
            for (int i = 0; i < MAX_S; i++) {
                if (s[i].active && hypot(gx + 0.5 - s[i].x, gy + 0.5 - s[i].y) <= RADIUS) {
                    cov++; break;
                }
            }
        }
    }
    return 100.0 * cov / (GRID * GRID);
}

double fitness(vector<Sensor>& s) {
    int cnt = 0;
    return coverage(s, cnt) - 2.5 * cnt;
}

double randD(double a, double b) { return a + (b - a) * ((double)rand() / RAND_MAX); }

int main() {
    srand(42);
    vector<vector<Sensor>> pop(POP, vector<Sensor>(MAX_S));
    for (int i = 0; i < POP; i++)
        for (int j = 0; j < MAX_S; j++)
            pop[i][j] = {randD(0, GRID), randD(0, GRID), (rand() % 10 < 7)};

    vector<Sensor> best = pop[0];
    double bestFit = fitness(best);

    for (int g = 0; g < GENS; g++) {
        sort(pop.begin(), pop.end(), [](vector<Sensor>& a, vector<Sensor>& b) {
            return fitness(a) > fitness(b);
        });
        if (fitness(pop[0]) > bestFit) { bestFit = fitness(pop[0]); best = pop[0]; }
        vector<vector<Sensor>> nextPop = {pop[0], pop[1]};
        while ((int)nextPop.size() < POP) {
            vector<Sensor>& p1 = pop[rand() % (POP / 2)];
            vector<Sensor>& p2 = pop[rand() % (POP / 2)];
            vector<Sensor> c(MAX_S);
            for (int i = 0; i < MAX_S; i++) {
                c[i] = (rand() % 2) ? p1[i] : p2[i];
                if (rand() % 100 < 15) c[i].x = randD(0, GRID);
                if (rand() % 100 < 15) c[i].y = randD(0, GRID);
                if (rand() % 100 < 10) c[i].active = !c[i].active;
            }
            nextPop.push_back(c);
        }
        pop = nextPop;
    }

    int cnt = 0;
    double cov = coverage(best, cnt);
    cout << "Active Sensors: " << cnt << "/" << MAX_S << " | Coverage: " << cov << "%\n";
    for (int i = 0; i < MAX_S; i++)
        if (best[i].active) cout << "  Sensor " << i + 1 << ": (" << best[i].x << ", " << best[i].y << ")\n";
    return 0;
}
