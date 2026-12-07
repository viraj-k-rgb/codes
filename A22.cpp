// Problem 22: N-Queens Problem using CSP
#include <bits/stdc++.h>
using namespace std;

const int N = 8;
int colOfRow[N];

bool isSafe(int row, int col) {
    for (int r = 0; r < row; r++) {
        if (colOfRow[r] == col || abs(colOfRow[r] - col) == abs(r - row))
            return false;
    }
    return true;
}

bool solve(int row) {
    if (row == N) return true;
    for (int col = 0; col < N; col++) {
        if (isSafe(row, col)) {
            colOfRow[row] = col;
            if (solve(row + 1)) return true;
            colOfRow[row] = -1;
        }
    }
    return false;
}

int main() {
    fill(colOfRow, colOfRow + N, -1);
    if (solve(0)) {
        cout << N << "-Queens Solution:\n";
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < N; c++)
                cout << (colOfRow[r] == c ? "Q " : ". ");
            cout << "\n";
        }
    }
    return 0;
}
