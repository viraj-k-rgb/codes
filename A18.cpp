// Problem 18: Airline Crew Assignment using CSP
#include <bits/stdc++.h>
using namespace std;

const int FLIGHTS = 4, CREWS = 4;
string fName[FLIGHTS] = {"FL101", "FL102", "FL103", "FL104"};
int fStart[FLIGHTS] = {8, 10, 12, 15};
int fEnd[FLIGHTS] = {11, 13, 15, 18};
string fQual[FLIGHTS] = {"B737", "A320", "B737", "A320"};

string cName[CREWS] = {"Crew1 (Raj)", "Crew2 (Neha)", "Crew3 (Sam)", "Crew4 (Tia)"};
string cQual[CREWS] = {"B737", "B737", "A320", "A320"};
int maxDuty[CREWS] = {8, 6, 8, 6};
int dutyUsed[CREWS] = {0};
int assignCrew[FLIGHTS];

bool overlaps(int a, int b) {
    return !(fEnd[a] <= fStart[b] || fEnd[b] <= fStart[a]);
}

bool solve(int f) {
    if (f == FLIGHTS) return true;
    int dur = fEnd[f] - fStart[f];
    for (int c = 0; c < CREWS; c++) {
        if (cQual[c] != fQual[f]) continue;
        if (dutyUsed[c] + dur > maxDuty[c]) continue;
        bool conflict = false;
        for (int prev = 0; prev < f; prev++) {
            if (assignCrew[prev] == c && overlaps(prev, f)) conflict = true;
        }
        if (conflict) continue;

        assignCrew[f] = c;
        dutyUsed[c] += dur;
        if (solve(f + 1)) return true;
        dutyUsed[c] -= dur;
        assignCrew[f] = -1;
    }
    return false;
}

int main() {
    fill(assignCrew, assignCrew + FLIGHTS, -1);
    if (solve(0)) {
        cout << "Airline Crew Assignment:\n";
        for (int f = 0; f < FLIGHTS; f++)
            cout << "  " << fName[f] << " -> " << cName[assignCrew[f]] << "\n";
    } else {
        cout << "No valid crew assignment.\n";
    }
    return 0;
}
