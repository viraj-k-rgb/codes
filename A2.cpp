// Problem 2: Connect-3 Game (4x4 Grid) using Minimax
#include <bits/stdc++.h>
using namespace std;

const int R = 4, C = 4;
char board[R][C];

void printBoard() {
    cout << "\n0 1 2 3\n";
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << board[i][j] << " ";
        cout << "\n";
    }
}

int getRow(int col) {
    for (int i = R - 1; i >= 0; i--)
        if (board[i][col] == '.') return i;
    return -1;
}

bool checkWin(char p) {
    for (int i = 0; i < R; i++)
        for (int j = 0; j <= C - 3; j++)
            if (board[i][j] == p && board[i][j+1] == p && board[i][j+2] == p) return true;

    for (int i = 0; i <= R - 3; i++)
        for (int j = 0; j < C; j++)
            if (board[i][j] == p && board[i+1][j] == p && board[i+2][j] == p) return true;

    for (int i = 0; i <= R - 3; i++)
        for (int j = 0; j <= C - 3; j++)
            if (board[i][j] == p && board[i+1][j+1] == p && board[i+2][j+2] == p) return true;

    for (int i = 2; i < R; i++)
        for (int j = 0; j <= C - 3; j++)
            if (board[i][j] == p && board[i-1][j+1] == p && board[i-2][j+2] == p) return true;

    return false;
}

bool isFull() {
    for (int j = 0; j < C; j++)
        if (board[0][j] == '.') return false;
    return true;
}

int minimax(int depth, bool isMax) {
    if (checkWin('X')) return 100 - depth;
    if (checkWin('O')) return -100 + depth;
    if (isFull() || depth == 6) return 0;

    if (isMax) {
        int best = -1000;
        for (int c = 0; c < C; c++) {
            int r = getRow(c);
            if (r != -1) {
                board[r][c] = 'X';
                best = max(best, minimax(depth + 1, false));
                board[r][c] = '.';
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int c = 0; c < C; c++) {
            int r = getRow(c);
            if (r != -1) {
                board[r][c] = 'O';
                best = min(best, minimax(depth + 1, true));
                board[r][c] = '.';
            }
        }
        return best;
    }
}

int bestMove(bool isMax) {
    int col = -1, bestVal = isMax ? -1000 : 1000;
    for (int c = 0; c < C; c++) {
        int r = getRow(c);
        if (r != -1) {
            board[r][c] = isMax ? 'X' : 'O';
            int val = minimax(0, !isMax);
            board[r][c] = '.';
            if ((isMax && val > bestVal) || (!isMax && val < bestVal)) {
                bestVal = val;
                col = c;
            }
        }
    }
    return col;
}

int main() {
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) board[i][j] = '.';

    bool maxTurn = true;
    while (true) {
        printBoard();
        if (checkWin('X')) { cout << "Player 1 (X) Wins!\n"; break; }
        if (checkWin('O')) { cout << "Player 2 (O) Wins!\n"; break; }
        if (isFull()) { cout << "Draw!\n"; break; }

        if (maxTurn) {
            int c = bestMove(true);
            board[getRow(c)][c] = 'X';
            cout << "MAX (X) plays column " << c << "\n";
        } else {
            int c;
            cout << "Enter column (0-3) for MIN (O): ";
            if (!(cin >> c)) c = bestMove(false);
            if (c < 0 || c >= C || getRow(c) == -1) {
                cout << "Invalid column!\n";
                continue;
            }
            board[getRow(c)][c] = 'O';
        }
        maxTurn = !maxTurn;
    }
    return 0;
}
