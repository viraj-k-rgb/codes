// Problem 31: Network Routing Optimization using GA (10 Routers)
#include <bits/stdc++.h>
using namespace std;

const int N = 10, SRC = 0, DST = 9, POP = 40, GENS = 60;
int linkCost[N][N] = {0};

vector<int> randomPath() {
    while (true) {
        vector<int> path = {SRC};
        bool vis[N] = {false};
        vis[SRC] = true;
        int cur = SRC;
        while (cur != DST) {
            vector<int> nbrs;
            for (int v = 0; v < N; v++)
                if (linkCost[cur][v] > 0 && !vis[v]) nbrs.push_back(v);
            if (nbrs.empty()) break;
            cur = nbrs[rand() % nbrs.size()];
            vis[cur] = true;
            path.push_back(cur);
        }
        if (cur == DST) return path;
    }
}

int pathCost(vector<int>& p) {
    int s = 0;
    for (int i = 0; i + 1 < (int)p.size(); i++) s += linkCost[p[i]][p[i + 1]];
    return s;
}

int main() {
    srand(42);
    int edges[15][3] = {
        {0,1,4},{0,2,2},{1,3,5},{1,4,10},{2,3,3},{2,5,8},{3,4,2},{3,6,6},
        {4,7,4},{5,6,3},{5,8,5},{6,7,2},{6,9,7},{7,9,3},{8,9,4}
    };
    for (int i = 0; i < 15; i++)
        linkCost[edges[i][0]][edges[i][1]] = linkCost[edges[i][1]][edges[i][0]] = edges[i][2];

    vector<vector<int>> pop(POP);
    for (int i = 0; i < POP; i++) pop[i] = randomPath();

    vector<int> best = pop[0];
    int bestC = pathCost(best);

    for (int g = 0; g < GENS; g++) {
        sort(pop.begin(), pop.end(), [](vector<int>& a, vector<int>& b) {
            return pathCost(a) < pathCost(b);
        });
        if (pathCost(pop[0]) < bestC) { bestC = pathCost(pop[0]); best = pop[0]; }
        vector<vector<int>> nextPop = {pop[0], pop[1]};
        while ((int)nextPop.size() < POP) {
            vector<int> c = pop[rand() % (POP / 2)];
            if (rand() % 100 < 30) c = randomPath();
            nextPop.push_back(c);
        }
        pop = nextPop;
    }

    cout << "Optimal Network Path: ";
    for (int i = 0; i < (int)best.size(); i++)
        cout << "R" << best[i] << (i + 1 < (int)best.size() ? " -> " : "\n");
    cout << "Minimum Routing Cost: " << bestC << "\n";
    return 0;
}
