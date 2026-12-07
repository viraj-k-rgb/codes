// Problem 16: Hospital Employee Shift Scheduling using CSP
#include <bits/stdc++.h>
using namespace std;

const int EMP = 6, SHIFTS = 3;
string empNames[EMP] = {"Alice", "Bob", "Carol", "Dave", "Eve", "Frank"};
string shiftNames[SHIFTS] = {"Morning", "Afternoon", "Night"};
bool avail[EMP][SHIFTS] = {
    {1, 1, 0}, {1, 0, 1}, {0, 1, 1},
    {1, 1, 1}, {1, 1, 0}, {0, 1, 1}
};
int minStaff[SHIFTS] = {2, 2, 2};
int assignShift[EMP];
int shiftCount[SHIFTS] = {0};

bool solve(int idx) {
    if (idx == EMP) {
        for (int s = 0; s < SHIFTS; s++)
            if (shiftCount[s] < minStaff[s]) return false;
        return true;
    }
    for (int s = 0; s < SHIFTS; s++) {
        if (avail[idx][s]) {
            assignShift[idx] = s;
            shiftCount[s]++;
            if (solve(idx + 1)) return true;
            shiftCount[s]--;
            assignShift[idx] = -1;
        }
    }
    return false;
}

int main() {
    if (solve(0)) {
        cout << "Hospital Shift Schedule:\n";
        for (int i = 0; i < EMP; i++)
            cout << "  " << empNames[i] << " -> " << shiftNames[assignShift[i]] << "\n";
    } else {
        cout << "No valid schedule found.\n";
    }
    return 0;
}
