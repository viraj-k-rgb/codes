// Problem 61: College Timetable Generator using Search Algorithm (DFS)
#include <bits/stdc++.h>
using namespace std;

const int N = 5, SLOTS = 4, ROOMS = 3;
string course[N] = {"AI", "CN", "DBMS", "OS", "ML"};
string faculty[N] = {"Faculty A", "Faculty B", "Faculty A", "Faculty C", "Faculty B"};
string group[N] = {"Group 1", "Group 1", "Group 2", "Group 2", "Group 3"};
int slotOf[N], roomOf[N];

bool isValid(int idx, int sl, int rm) {
    for (int i = 0; i < idx; i++) {
        if (slotOf[i] == sl) {
            if (roomOf[i] == rm || faculty[i] == faculty[idx] || group[i] == group[idx])
                return false;
        }
    }
    return true;
}

bool dfsSearch(int idx) {
    if (idx == N) return true;
    for (int sl = 0; sl < SLOTS; sl++) {
        for (int rm = 0; rm < ROOMS; rm++) {
            if (isValid(idx, sl, rm)) {
                slotOf[idx] = sl;
                roomOf[idx] = rm;
                if (dfsSearch(idx + 1)) return true;
                slotOf[idx] = -1;
                roomOf[idx] = -1;
            }
        }
    }
    return false;
}

int main() {
    fill(slotOf, slotOf + N, -1);
    fill(roomOf, roomOf + N, -1);
    if (dfsSearch(0)) {
        cout << "College Timetable (Search Algorithm):\n";
        for (int i = 0; i < N; i++)
            cout << "  " << course[i] << " (" << faculty[i] << ", " << group[i]
                 << ") -> Slot " << slotOf[i] + 1 << ", Room " << roomOf[i] + 1 << "\n";
    }
    return 0;
}
