// Problem 58: Examination Timetable Optimization using ACO
#include <bits/stdc++.h>
using namespace std;

const int SUBJ = 8, SLOTS = 5, ANTS = 25, ITERS = 50;
int conflict[SUBJ][SUBJ] = {0};
double pher[SUBJ][SLOTS];

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    int pairs[10][2] = {{0,1},{0,2},{1,3},{2,4},{3,5},{4,6},{5,7},{6,0},{2,7},{1,5}};
    for (int i = 0; i < 10; i++) conflict[pairs[i][0]][pairs[i][1]] = conflict[pairs[i][1]][pairs[i][0]] = 1;
    for (int s = 0; s < SUBJ; s++) for (int sl = 0; sl < SLOTS; sl++) pher[s][sl] = 1.0;

    vector<int> bestTT(SUBJ, 0);
    int bestConf = 1e9;

    for (int it = 0; it < ITERS; it++) {
        vector<vector<int>> tts(ANTS, vector<int>(SUBJ));
        int confs[ANTS];
        for (int k = 0; k < ANTS; k++) {
            for (int s = 0; s < SUBJ; s++) {
                double sum = 0; for (int sl = 0; sl < SLOTS; sl++) sum += pher[s][sl];
                double pick = rand01() * sum, acc = 0;
                int chosen = SLOTS - 1;
                for (int sl = 0; sl < SLOTS; sl++) { acc += pher[s][sl]; if (acc >= pick) { chosen = sl; break; } }
                tts[k][s] = chosen;
            }
            int c = 0;
            for (int i = 0; i < SUBJ; i++)
                for (int j = i + 1; j < SUBJ; j++)
                    if (conflict[i][j] && tts[k][i] == tts[k][j]) c++;
            confs[k] = c;
            if (c < bestConf) { bestConf = c; bestTT = tts[k]; }
        }
        for (int s = 0; s < SUBJ; s++) for (int sl = 0; sl < SLOTS; sl++) pher[s][sl] *= 0.6;
        for (int k = 0; k < ANTS; k++) {
            double dep = 10.0 / (1.0 + confs[k]);
            for (int s = 0; s < SUBJ; s++) pher[s][tts[k][s]] += dep;
        }
        if (bestConf == 0) break;
    }

    cout << "Optimized Examination Timetable (ACO):\n";
    for (int s = 0; s < SUBJ; s++) cout << "  Subject " << s + 1 << " -> Slot " << bestTT[s] + 1 << "\n";
    cout << "Total Conflicts: " << bestConf << "\n";
    return 0;
}
