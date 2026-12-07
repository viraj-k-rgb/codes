// Problem 21: Student Project Group Allocation using CSP
#include <bits/stdc++.h>
using namespace std;

const int PROJ = 3, GRP = 4;
string projNames[PROJ] = {"AI Chatbot", "Cloud App", "Health App"};
vector<string> reqSkills[PROJ] = {{"Python", "NLP"}, {"Docker", "Go"}, {"Flutter", "SQL"}};

string grpNames[GRP] = {"Group A", "Group B", "Group C", "Group D"};
vector<int> grpStudents[GRP] = {{0, 1}, {1, 2}, {3, 4}, {5, 6}};
vector<string> grpSkills[GRP] = {{"Python", "NLP", "SQL"}, {"Docker", "Go"}, {"Docker", "Go"}, {"Flutter", "SQL"}};

int assignG[PROJ];
bool usedStudent[10] = {false};

bool hasSkills(int g, int p) {
    for (string req : reqSkills[p]) {
        bool ok = false;
        for (string s : grpSkills[g]) if (s == req) ok = true;
        if (!ok) return false;
    }
    return true;
}

bool solve(int p) {
    if (p == PROJ) return true;
    for (int g = 0; g < GRP; g++) {
        if (!hasSkills(g, p)) continue;
        bool conflict = false;
        for (int st : grpStudents[g]) if (usedStudent[st]) conflict = true;
        if (conflict) continue;

        assignG[p] = g;
        for (int st : grpStudents[g]) usedStudent[st] = true;
        if (solve(p + 1)) return true;
        for (int st : grpStudents[g]) usedStudent[st] = false;
        assignG[p] = -1;
    }
    return false;
}

int main() {
    fill(assignG, assignG + PROJ, -1);
    if (solve(0)) {
        cout << "Project Allocation (CSP):\n";
        for (int p = 0; p < PROJ; p++)
            cout << "  " << projNames[p] << " -> " << grpNames[assignG[p]] << "\n";
    } else {
        cout << "No valid allocation.\n";
    }
    return 0;
}
