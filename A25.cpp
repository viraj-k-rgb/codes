// Problem 25: Examination Timetable Optimization using GA (10 Subjects, 15 Slots)
#include <bits/stdc++.h>
using namespace std;

const int SUBJ = 10, SLOTS = 15, POP = 50, GENS = 120;
int conflict[SUBJ][SUBJ] = {0};

int countConflicts(vector<int>& tt) {
    int c = 0;
    for (int i = 0; i < SUBJ; i++)
        for (int j = i + 1; j < SUBJ; j++)
            if (conflict[i][j] && tt[i] == tt[j]) c++;
    return c;
}

int main() {
    srand(42);
    int pairs[12][2] = {{0,1},{0,2},{1,3},{2,4},{3,5},{4,6},{5,7},{6,8},{7,9},{8,0},{1,6},{2,7}};
    for (int i = 0; i < 12; i++) conflict[pairs[i][0]][pairs[i][1]] = conflict[pairs[i][1]][pairs[i][0]] = 1;

    vector<vector<int>> pop(POP, vector<int>(SUBJ));
    for (int i = 0; i < POP; i++)
        for (int j = 0; j < SUBJ; j++) pop[i][j] = rand() % SLOTS;

    vector<int> best = pop[0];
    int bestConf = countConflicts(best);

    for (int g = 0; g < GENS; g++) {
        sort(pop.begin(), pop.end(), [](vector<int>& a, vector<int>& b) {
            return countConflicts(a) < countConflicts(b);
        });
        if (countConflicts(pop[0]) < bestConf) { bestConf = countConflicts(pop[0]); best = pop[0]; }
        if (bestConf == 0) break;

        vector<vector<int>> nextPop = {pop[0], pop[1]};
        while ((int)nextPop.size() < POP) {
            vector<int>& p1 = pop[rand() % (POP / 2)];
            vector<int>& p2 = pop[rand() % (POP / 2)];
            vector<int> child(SUBJ);
            int cut = rand() % SUBJ;
            for (int i = 0; i < SUBJ; i++) child[i] = (i < cut) ? p1[i] : p2[i];
            if (rand() % 100 < 25) child[rand() % SUBJ] = rand() % SLOTS;
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "Optimized Examination Timetable (GA):\n";
    for (int i = 0; i < SUBJ; i++)
        cout << "  Subject " << i + 1 << " -> Day " << best[i] / 3 + 1 << ", Slot " << best[i] % 3 + 1 << "\n";
    cout << "Total Conflicts: " << bestConf << "\n";
    return 0;
}
