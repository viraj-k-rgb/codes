// Problem 14: University Examination Timetable using CSP
#include <bits/stdc++.h>
using namespace std;

const int N = 5;
const int TOTAL_SLOTS = 12; // 3 days * 4 slots
string subjects[N] = {"AI", "CN", "DBMS", "OS", "ML"};
int conflict[N][N] = {
    {0, 1, 1, 0, 1},
    {1, 0, 1, 1, 0},
    {1, 1, 0, 1, 1},
    {0, 1, 1, 0, 1},
    {1, 0, 1, 1, 0}
};
int assigned[N];

bool isSafe(int subj, int slot) {
    for (int i = 0; i < N; i++)
        if (conflict[subj][i] && assigned[i] == slot) return false;
    return true;
}

bool solve(int idx) {
    if (idx == N) return true;
    for (int s = 0; s < TOTAL_SLOTS; s++) {
        if (isSafe(idx, s)) {
            assigned[idx] = s;
            if (solve(idx + 1)) return true;
            assigned[idx] = -1;
        }
    }
    return false;
}

int main() {
    for (int i = 0; i < N; i++) assigned[i] = -1;
    if (solve(0)) {
        cout << "Examination Timetable (CSP):\n";
        for (int i = 0; i < N; i++) {
            cout << subjects[i] << " -> Day " << (assigned[i] / 4 + 1)
                 << ", Slot " << (assigned[i] % 4 + 1) << "\n";
        }
    } else {
        cout << "No valid timetable found.\n";
    }
    return 0;
}
