// Problem 19: Manufacturing Job Scheduling using CSP
#include <bits/stdc++.h>
using namespace std;

const int OPS = 6, MAX_T = 12;
int jobOf[OPS] = {0, 0, 0, 1, 1, 1};
int machOf[OPS] = {0, 1, 2, 1, 0, 2};
int durOf[OPS] = {2, 3, 2, 2, 3, 2};
int startT[OPS];

bool isSafe(int idx, int st) {
    if (st + durOf[idx] > MAX_T) return false;
    for (int prev = 0; prev < idx; prev++) {
        if (jobOf[prev] == jobOf[idx] && st < startT[prev] + durOf[prev]) return false;
        if (machOf[prev] == machOf[idx]) {
            int s1 = startT[prev], e1 = s1 + durOf[prev];
            int s2 = st, e2 = st + durOf[idx];
            if (!(e1 <= s2 || e2 <= s1)) return false;
        }
    }
    return true;
}

bool solve(int idx) {
    if (idx == OPS) return true;
    for (int t = 0; t <= MAX_T - durOf[idx]; t++) {
        if (isSafe(idx, t)) {
            startT[idx] = t;
            if (solve(idx + 1)) return true;
            startT[idx] = -1;
        }
    }
    return false;
}

int main() {
    fill(startT, startT + OPS, -1);
    if (solve(0)) {
        cout << "Job Schedule (CSP):\n";
        for (int i = 0; i < OPS; i++)
            cout << "  Job " << jobOf[i] + 1 << " (Machine " << machOf[i] + 1 << "): ["
                 << startT[i] << ", " << startT[i] + durOf[i] << "]\n";
    }
    return 0;
}
