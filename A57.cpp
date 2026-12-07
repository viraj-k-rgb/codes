// Problem 57: Telecom Tower Placement using ACO
#include <bits/stdc++.h>
using namespace std;

const int SITES = 8, ZONES = 10, ANTS = 20, ITERS = 40;
double costArr[SITES] = {12, 15, 10, 14, 11, 16, 13, 9};
vector<int> covers[SITES] = {
    {0,1,2}, {1,2,3,4}, {3,5}, {4,5,6,7}, {6,8}, {7,8,9}, {0,4,9}, {2,6}
};

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    double pher[SITES]; fill(pher, pher + SITES, 1.0);
    vector<int> bestSel(SITES, 0);
    double bestScore = -1e9, bestCov = 0, bestCost = 0;

    for (int it = 0; it < ITERS; it++) {
        vector<vector<int>> sols(ANTS, vector<int>(SITES, 0));
        double scores[ANTS];
        for (int k = 0; k < ANTS; k++) {
            double c = 0;
            bool zCov[ZONES] = {false};
            for (int s = 0; s < SITES; s++) {
                if (rand01() < pher[s] / (pher[s] + 1.0)) {
                    sols[k][s] = 1; c += costArr[s];
                    for (int z : covers[s]) zCov[z] = true;
                }
            }
            int cnt = 0; for (int z = 0; z < ZONES; z++) if (zCov[z]) cnt++;
            double covPct = 100.0 * cnt / ZONES;
            scores[k] = covPct - 1.2 * c;
            if (scores[k] > bestScore) { bestScore = scores[k]; bestSel = sols[k]; bestCov = covPct; bestCost = c; }
        }
        for (int s = 0; s < SITES; s++) pher[s] *= 0.7;
        for (int k = 0; k < ANTS; k++) if (scores[k] > 0) {
            for (int s = 0; s < SITES; s++) if (sols[k][s]) pher[s] += scores[k] / 50.0;
        }
    }

    cout << "Selected Tower Sites: ";
    for (int s = 0; s < SITES; s++) if (bestSel[s]) cout << "Site" << s + 1 << " ";
    cout << "\nCoverage: " << bestCov << "% | Cost: $" << bestCost << "k\n";
    return 0;
}
