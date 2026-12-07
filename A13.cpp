// Problem 13: Tic-Tac-Toe (Human vs AI using Minimax)
#include <bits/stdc++.h>
using namespace std;

char board[9] = {' ',' ',' ',' ',' ',' ',' ',' ',' '};

void printBoard() {
    cout << "\n";
    for (int i = 0; i < 9; i++) {
        cout << " " << (board[i] == ' ' ? char('1' + i) : board[i]) << " ";
        if (i % 3 != 2) cout << "|";
        else if (i != 8) cout << "\n---+---+---\n";
    }
    cout << "\n";
}

int evaluate() {
    int wins[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    for (int i = 0; i < 8; i++) {
        int a = wins[i][0], b = wins[i][1], c = wins[i][2];
        if (board[a] != ' ' && board[a] == board[b] && board[b] == board[c])
            return (board[a] == 'O') ? 10 : -10;
    }
    return 0;
}

bool movesLeft() {
    for (int i = 0; i < 9; i++) if (board[i] == ' ') return true;
    return false;
}

int minimax(int depth, bool isMax) {
    int score = evaluate();
    if (score == 10) return score - depth;
    if (score == -10) return score + depth;
    if (!movesLeft()) return 0;

    int best = isMax ? -1000 : 1000;
    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') {
            board[i] = isMax ? 'O' : 'X';
            int val = minimax(depth + 1, !isMax);
            board[i] = ' ';
            best = isMax ? max(best, val) : min(best, val);
        }
    }
    return best;
}

int bestMove(bool forAI) {
    int mv = -1, bestVal = forAI ? -1000 : 1000;
    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') {
            board[i] = forAI ? 'O' : 'X';
            int val = minimax(0, !forAI);
            board[i] = ' ';
            if ((forAI && val > bestVal) || (!forAI && val < bestVal)) {
                bestVal = val;
                mv = i;
            }
        }
    }
    return mv;
}

int main() {
    bool humanTurn = true;
    while (true) {
        printBoard();
        int score = evaluate();
        if (score == 10) { cout << "AI (O) wins!\n"; break; }
        if (score == -10) { cout << "Human (X) wins!\n"; break; }
        if (!movesLeft()) { cout << "Draw!\n"; break; }

        if (humanTurn) {
            int pos;
            cout << "Enter position (1-9): ";
            if (!(cin >> pos)) pos = bestMove(false) + 1;
            if (pos < 1 || pos > 9 || board[pos - 1] != ' ') {
                cout << "Invalid move!\n"; continue;
            }
            board[pos - 1] = 'X';
        } else {
            int mv = bestMove(true);
            board[mv] = 'O';
            cout << "AI (O) plays position " << mv + 1 << "\n";
        }
        humanTurn = !humanTurn;
    }
    return 0;
}
