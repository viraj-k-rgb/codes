// Problem 42: Solar Panel Tilt Angle Optimization using PSO
#include <bits/stdc++.h>
using namespace std;

const int SWARM = 25, ITERS = 50;
double MIN_ANG = 0, MAX_ANG = 90, OPT_TILT = 32.0;

double randD(double a, double b) { return a + (b - a) * ((double)rand() / RAND_MAX); }

double solarEnergy(double tilt) {
    double rad = (tilt - OPT_TILT) * 3.14159265 / 180.0;
    return 1000.0 * max(0.0, cos(rad));
}

int main() {
    srand(42);
    double pos[SWARM], vel[SWARM], pBest[SWARM], pBestVal[SWARM];
    double gBest = 0, gBestVal = -1;

    for (int i = 0; i < SWARM; i++) {
        pos[i] = randD(MIN_ANG, MAX_ANG);
        vel[i] = randD(-5, 5);
        pBest[i] = pos[i];
        pBestVal[i] = solarEnergy(pos[i]);
        if (pBestVal[i] > gBestVal) { gBestVal = pBestVal[i]; gBest = pos[i]; }
    }

    for (int it = 0; it < ITERS; it++) {
        for (int i = 0; i < SWARM; i++) {
            vel[i] = 0.7 * vel[i] + 1.5 * randD(0, 1) * (pBest[i] - pos[i])
                                  + 1.5 * randD(0, 1) * (gBest - pos[i]);
            pos[i] = max(MIN_ANG, min(MAX_ANG, pos[i] + vel[i]));
            double val = solarEnergy(pos[i]);
            if (val > pBestVal[i]) { pBestVal[i] = val; pBest[i] = pos[i]; }
            if (val > gBestVal) { gBestVal = val; gBest = pos[i]; }
        }
    }

    cout << "Initial Angle (0 deg) Energy: " << solarEnergy(0.0) << " W/m^2\n";
    cout << "Optimized Tilt Angle        : " << gBest << " deg\n";
    cout << "Maximum Solar Energy        : " << gBestVal << " W/m^2\n";
    return 0;
}
