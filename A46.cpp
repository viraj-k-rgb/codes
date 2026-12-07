// Problem 46: Medical Image Segmentation using PSO (Otsu Thresholding)
#include <bits/stdc++.h>
using namespace std;

int img[6][6] = {
    {25, 30, 28, 120, 125, 130},
    {32, 29, 118, 122, 210, 215},
    {27, 115, 128, 205, 220, 218},
    {30, 121, 212, 225, 219, 132},
    {24, 31, 126, 214, 129, 35},
    {22, 28, 33, 124, 38, 26}
};
int histArr[256] = {0};

double randD(double a, double b) { return a + (b - a) * ((double)rand() / RAND_MAX); }

double otsuVar(int t1, int t2) {
    if (t1 >= t2) return -1;
    int bounds[4] = {0, t1, t2, 256};
    double gMean = 0;
    for (int i = 0; i < 256; i++) gMean += i * histArr[i];
    gMean /= 36.0;

    double varB = 0;
    for (int k = 0; k < 3; k++) {
        double w = 0, mu = 0;
        for (int i = bounds[k]; i < bounds[k + 1]; i++) { w += histArr[i]; mu += i * histArr[i]; }
        if (w > 0) { mu /= w; w /= 36.0; varB += w * (mu - gMean) * (mu - gMean); }
    }
    return varB;
}

int main() {
    srand(42);
    for (int r = 0; r < 6; r++) for (int c = 0; c < 6; c++) histArr[img[r][c]]++;

    const int SWARM = 25, ITERS = 50;
    double pos[SWARM][2], vel[SWARM][2], pBest[SWARM][2], pBestVal[SWARM];
    double gBest[2] = {80, 170}, gBestVal = -1;

    for (int i = 0; i < SWARM; i++) {
        pos[i][0] = randD(20, 120); pos[i][1] = randD(130, 230);
        vel[i][0] = randD(-5, 5); vel[i][1] = randD(-5, 5);
        pBest[i][0] = pos[i][0]; pBest[i][1] = pos[i][1];
        pBestVal[i] = otsuVar((int)pos[i][0], (int)pos[i][1]);
        if (pBestVal[i] > gBestVal) { gBestVal = pBestVal[i]; gBest[0] = pos[i][0]; gBest[1] = pos[i][1]; }
    }

    for (int it = 0; it < ITERS; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int d = 0; d < 2; d++) {
                vel[i][d] = 0.7 * vel[i][d] + 1.5 * randD(0, 1) * (pBest[i][d] - pos[i][d])
                                            + 1.5 * randD(0, 1) * (gBest[d] - pos[i][d]);
                pos[i][d] = max(1.0, min(254.0, pos[i][d] + vel[i][d]));
            }
            if (pos[i][0] > pos[i][1]) swap(pos[i][0], pos[i][1]);
            double val = otsuVar((int)pos[i][0], (int)pos[i][1]);
            if (val > pBestVal[i]) { pBestVal[i] = val; pBest[i][0] = pos[i][0]; pBest[i][1] = pos[i][1]; }
            if (val > gBestVal) { gBestVal = val; gBest[0] = pos[i][0]; gBest[1] = pos[i][1]; }
        }
    }

    int T1 = (int)round(gBest[0]), T2 = (int)round(gBest[1]);
    cout << "Optimal Thresholds: T1=" << T1 << ", T2=" << T2 << "\nSegmented Image:\n";
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 6; c++)
            cout << (img[r][c] < T1 ? 0 : (img[r][c] < T2 ? 1 : 2)) << " ";
        cout << "\n";
    }
    return 0;
}
