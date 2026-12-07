// Problem 56: Medical Image Segmentation using ACO (Otsu Thresholding)
#include <bits/stdc++.h>
using namespace std;

int img[6][6] = {
    {25, 30, 28, 120, 125, 130}, {32, 29, 118, 122, 210, 215},
    {27, 115, 128, 205, 220, 218}, {30, 121, 212, 225, 219, 132},
    {24, 31, 126, 214, 129, 35}, {22, 28, 33, 124, 38, 26}
};
int histArr[256] = {0};

double rand01() { return (double)rand() / RAND_MAX; }

double otsuVar(int t1, int t2) {
    if (t1 >= t2) return -1;
    int b[4] = {0, t1, t2, 256};
    double gMean = 0;
    for (int i = 0; i < 256; i++) gMean += i * histArr[i];
    gMean /= 36.0;
    double varB = 0;
    for (int k = 0; k < 3; k++) {
        double w = 0, mu = 0;
        for (int i = b[k]; i < b[k + 1]; i++) { w += histArr[i]; mu += i * histArr[i]; }
        if (w > 0) { mu /= w; w /= 36.0; varB += w * (mu - gMean) * (mu - gMean); }
    }
    return varB;
}

int main() {
    srand(42);
    for (int r = 0; r < 6; r++) for (int c = 0; c < 6; c++) histArr[img[r][c]]++;

    vector<int> cands;
    for (int t = 20; t <= 230; t += 10) cands.push_back(t);
    int M = cands.size();
    vector<vector<double>> pher(2, vector<double>(M, 1.0));

    int bestT1 = 80, bestT2 = 170;
    double bestVar = -1;

    for (int it = 0; it < 40; it++) {
        int s1[20], s2[20];
        double vals[20];
        for (int k = 0; k < 20; k++) {
            double sum1 = 0; for (int i = 0; i < M; i++) sum1 += pher[0][i];
            double r1 = rand01() * sum1, acc = 0; int i1 = M - 1;
            for (int i = 0; i < M; i++) { acc += pher[0][i]; if (acc >= r1) { i1 = i; break; } }

            double sum2 = 0; for (int i = min(M - 1, i1 + 1); i < M; i++) sum2 += pher[1][i];
            double r2 = rand01() * sum2; acc = 0; int i2 = M - 1;
            for (int i = min(M - 1, i1 + 1); i < M; i++) { acc += pher[1][i]; if (acc >= r2) { i2 = i; break; } }

            s1[k] = i1; s2[k] = i2;
            vals[k] = otsuVar(cands[i1], cands[i2]);
            if (vals[k] > bestVar) { bestVar = vals[k]; bestT1 = cands[i1]; bestT2 = cands[i2]; }
        }
        for (int s = 0; s < 2; s++) for (int i = 0; i < M; i++) pher[s][i] *= 0.7;
        for (int k = 0; k < 20; k++) if (vals[k] > 0) {
            pher[0][s1[k]] += vals[k] / 1000.0;
            pher[1][s2[k]] += vals[k] / 1000.0;
        }
    }

    cout << "Optimal Thresholds: T1=" << bestT1 << ", T2=" << bestT2 << "\nSegmented Image:\n";
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 6; c++)
            cout << (img[r][c] < bestT1 ? 0 : (img[r][c] < bestT2 ? 1 : 2)) << " ";
        cout << "\n";
    }
    return 0;
}
