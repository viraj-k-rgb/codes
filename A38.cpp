// Problem 38: Wireless Sensor Network Placement using PSO
#include <bits/stdc++.h>
using namespace std;

const int SENSORS = 6, DIM = 12, GRID = 20, SWARM = 25, ITERS = 60;
double RADIUS = 5.5;

double randD(double a, double b) { return a + (b - a) * ((double)rand() / RAND_MAX); }

double coverage(double p[]) {
    int cov = 0;
    for (int gx = 0; gx < GRID; gx++) {
        for (int gy = 0; gy < GRID; gy++) {
            for (int s = 0; s < SENSORS; s++) {
                if (hypot(gx + 0.5 - p[2 * s], gy + 0.5 - p[2 * s + 1]) <= RADIUS) {
                    cov++; break;
                }
            }
        }
    }
    return 100.0 * cov / (GRID * GRID);
}

int main() {
    srand(42);
    double pos[SWARM][DIM], vel[SWARM][DIM], pBest[SWARM][DIM], pBestVal[SWARM];
    double gBest[DIM], gBestVal = -1;

    for (int i = 0; i < SWARM; i++) {
        for (int d = 0; d < DIM; d++) {
            pos[i][d] = randD(0, GRID);
            vel[i][d] = randD(-1, 1);
            pBest[i][d] = pos[i][d];
        }
        pBestVal[i] = coverage(pos[i]);
        if (pBestVal[i] > gBestVal) {
            gBestVal = pBestVal[i];
            for (int d = 0; d < DIM; d++) gBest[d] = pos[i][d];
        }
    }

    for (int it = 0; it < ITERS; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int d = 0; d < DIM; d++) {
                vel[i][d] = 0.7 * vel[i][d] + 1.5 * randD(0, 1) * (pBest[i][d] - pos[i][d])
                                            + 1.5 * randD(0, 1) * (gBest[d] - pos[i][d]);
                pos[i][d] = max(0.0, min((double)GRID, pos[i][d] + vel[i][d]));
            }
            double val = coverage(pos[i]);
            if (val > pBestVal[i]) { pBestVal[i] = val; for (int d = 0; d < DIM; d++) pBest[i][d] = pos[i][d]; }
            if (val > gBestVal) { gBestVal = val; for (int d = 0; d < DIM; d++) gBest[d] = pos[i][d]; }
        }
    }

    cout << "Max Area Coverage: " << gBestVal << "%\n";
    for (int s = 0; s < SENSORS; s++)
        cout << "  Sensor " << s + 1 << ": (" << gBest[2 * s] << ", " << gBest[2 * s + 1] << ")\n";
    return 0;
}
