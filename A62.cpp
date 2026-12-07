// Problem 62: College Timetable Generator using CSP Algorithm (Backtracking + MRV)
#include <bits/stdc++.h>
using namespace std;

const int N = 5, SLOTS = 4, ROOMS = 3;
string course[N] = {"AI", "CN", "DBMS", "OS", "ML"};
string faculty[N] = {"Faculty A", "Faculty B", "Faculty A", "Faculty C", "Faculty B"};
string group[N] = {"Group 1", "Group 1", "Group 2", "Group 2", "Group 3"};
int slotOf[N], roomOf[N];

bool isConsistent(int var, int sl, int rm) {
    for (int i = 0; i < N; i++) {
        if (slotOf[i] == -1) continue;
        if (slotOf[i] == sl) {
            if (roomOf[i] == rm || faculty[i] == faculty[var] || group[i] == group[var])
                return false;
        }
    }
    return true;
}

int selectMRV() {
    int best = -1, minDom = 1e9;
    for (int v = 0; v < N; v++) {
        if (slotOf[v] != -1) continue;
        int dom = 0;
        for (int sl = 0; sl < SLOTS; sl++)
            for (int rm = 0; rm < ROOMS; rm++)
                if (isConsistent(v, sl, rm)) dom++;
        if (dom < minDom) { minDom = dom; best = v; }
    }
    return best;
}

bool solveCSP() {
    int var = selectMRV();
    if (var == -1) return true;
    for (int sl = 0; sl < SLOTS; sl++) {
        for (int rm = 0; rm < ROOMS; rm++) {
            if (isConsistent(var, sl, rm)) {
                slotOf[var] = sl;
                roomOf[var] = rm;
                if (solveCSP()) return true;
                slotOf[var] = -1;
                roomOf[var] = -1;
            }
        }
    }
    return false;
}

int main() {
    fill(slotOf, slotOf + N, -1);
    fill(roomOf, roomOf + N, -1);
    if (solveCSP()) {
        cout << "College Timetable (CSP with MRV):\n";
        for (int i = 0; i < N; i++)
            cout << "  " << course[i] << " (" << faculty[i] << ", " << group[i]
                 << ") -> Slot " << slotOf[i] + 1 << ", Room " << roomOf[i] + 1 << "\n";
    }
    return 0;
}
