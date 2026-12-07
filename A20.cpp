// Problem 20: Logistics Delivery Assignment using CSP (5 Vehicles, 10 Locations)
#include <bits/stdc++.h>
using namespace std;

const int VEH = 5, LOC = 10;
int vCap[VEH] = {30, 35, 25, 40, 30};
int vMaxTime[VEH] = {10, 12, 10, 14, 12};
int locWt[LOC] = {10, 12, 15, 8, 14, 10, 18, 11, 9, 12};
int locTime[LOC] = {8, 10, 12, 9, 11, 10, 13, 9, 11, 12};
int assignV[LOC], loadV[VEH] = {0};

bool solve(int idx) {
    if (idx == LOC) return true;
    for (int v = 0; v < VEH; v++) {
        if (loadV[v] + locWt[idx] <= vCap[v] && vMaxTime[v] >= locTime[idx]) {
            assignV[idx] = v;
            loadV[v] += locWt[idx];
            if (solve(idx + 1)) return true;
            loadV[v] -= locWt[idx];
            assignV[idx] = -1;
        }
    }
    return false;
}

int main() {
    fill(assignV, assignV + LOC, -1);
    if (solve(0)) {
        cout << "Logistics Delivery Assignment (CSP):\n";
        for (int i = 0; i < LOC; i++)
            cout << "  Location " << i + 1 << " (wt=" << locWt[i] << ") -> Vehicle " << assignV[i] + 1 << "\n";
    } else {
        cout << "No valid assignment.\n";
    }
    return 0;
}
