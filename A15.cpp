// Problem 15: University Classroom Allocation using CSP
#include <bits/stdc++.h>
using namespace std;

const int ROOMS = 5;
const int COURSES = 6;
string roomName[ROOMS] = {"R101", "R102", "R103", "R104", "R105"};
int roomCap[ROOMS] = {40, 50, 60, 70, 80};
string courseName[COURSES] = {"CS101", "CS102", "CS103", "CS104", "CS105", "CS106"};
int courseSize[COURSES] = {35, 45, 55, 65, 75, 30};

int assignRoom[COURSES];
bool usedRoom[ROOMS];

bool solve(int idx, int totalCourses) {
    if (idx == totalCourses) return true;
    for (int r = 0; r < ROOMS; r++) {
        if (!usedRoom[r] && roomCap[r] >= courseSize[idx]) {
            usedRoom[r] = true;
            assignRoom[idx] = r;
            if (solve(idx + 1, totalCourses)) return true;
            usedRoom[r] = false;
            assignRoom[idx] = -1;
        }
    }
    return false;
}

int main() {
    fill(assignRoom, assignRoom + COURSES, -1);
    fill(usedRoom, usedRoom + ROOMS, false);

    if (solve(0, COURSES)) {
        for (int i = 0; i < COURSES; i++)
            cout << courseName[i] << " -> " << roomName[assignRoom[i]] << "\n";
    } else {
        cout << "Cannot assign 6 simultaneous courses to 5 classrooms.\n";
        cout << "Allocating first 5 courses:\n";
        fill(assignRoom, assignRoom + COURSES, -1);
        fill(usedRoom, usedRoom + ROOMS, false);
        solve(0, 5);
        for (int i = 0; i < 5; i++)
            cout << "  " << courseName[i] << " -> " << roomName[assignRoom[i]] << "\n";
        cout << "  " << courseName[5] << " -> Deferred\n";
    }
    return 0;
}
