// Problem 51: Manufacturing Job Scheduling using ACO (5 Machines, 10 Jobs)
#include <bits/stdc++.h>
using namespace std;

const int JOBS = 10, MACH = 5, ANTS = 20, ITERS = 40;
int proc[JOBS][MACH] = {
    {3,2,4,1,5}, {2,5,3,4,2}, {4,3,2,5,3}, {1,4,5,2,4}, {5,2,3,3,1},
    {3,4,2,4,3}, {2,3,4,2,5}, {4,2,5,3,2}, {3,5,2,1,4}, {2,3,3,4,2}
};
double pher[JOBS][JOBS];

double rand01() { return (double)rand() / RAND_MAX; }

int makespan(vector<int>& seq) {
    int fin[JOBS][MACH] = {0};
    for (int i = 0; i < JOBS; i++) {
        int j = seq[i];
        for (int m = 0; m < MACH; m++) {
            int pj = (m > 0) ? fin[i][m - 1] : 0;
            int pm = (i > 0) ? fin[i - 1][m] : 0;
            fin[i][m] = max(pj, pm) + proc[j][m];
        }
    }
    return fin[JOBS - 1][MACH - 1];
}

int main() {
    srand(42);
    for (int i = 0; i < JOBS; i++) for (int j = 0; j < JOBS; j++) pher[i][j] = 1.0;
    vector<int> bestSeq;
    int bestMS = 1e9;

    for (int it = 0; it < ITERS; it++) {
        vector<vector<int>> seqs(ANTS);
        vector<int> mss(ANTS);
        for (int k = 0; k < ANTS; k++) {
            bool used[JOBS] = {false};
            for (int pos = 0; pos < JOBS; pos++) {
                double w[JOBS] = {0}, sum = 0;
                for (int j = 0; j < JOBS; j++) {
                    if (!used[j]) {
                        int tp = 0; for (int m = 0; m < MACH; m++) tp += proc[j][m];
                        w[j] = pher[pos][j] / tp;
                        sum += w[j];
                    }
                }
                double pick = rand01() * sum, acc = 0;
                int chosen = -1;
                for (int j = 0; j < JOBS; j++) {
                    if (!used[j]) { acc += w[j]; if (acc >= pick) { chosen = j; break; } }
                }
                if (chosen == -1) for (int j = 0; j < JOBS; j++) if (!used[j]) { chosen = j; break; }
                used[chosen] = true;
                seqs[k].push_back(chosen);
            }
            mss[k] = makespan(seqs[k]);
            if (mss[k] < bestMS) { bestMS = mss[k]; bestSeq = seqs[k]; }
        }
        for (int i = 0; i < JOBS; i++) for (int j = 0; j < JOBS; j++) pher[i][j] *= 0.6;
        for (int k = 0; k < ANTS; k++) {
            double dep = 100.0 / mss[k];
            for (int pos = 0; pos < JOBS; pos++) pher[pos][seqs[k][pos]] += dep;
        }
    }

    cout << "Optimized Job Sequence: ";
    for (int j : bestSeq) cout << "J" << j + 1 << " ";
    cout << "\nMinimum Production Time: " << bestMS << " hours\n";
    return 0;
}
