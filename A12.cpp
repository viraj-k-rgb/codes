// Problem 12: Technical Symposium using Partial Order Planning
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N = 7;
    string tasks[N] = {"Start", "VenueBooking", "SpeakerConfirmation", "InvitationDistribution",
                       "EquipmentInstallation", "FinalPreparation", "Finish"};

    vector<int> adj[N];
    int indeg[N] = {0};

    // Causal ordering links
    int edges[8][2] = {{0,1}, {0,2}, {1,3}, {2,3}, {1,4}, {3,5}, {4,5}, {5,6}};
    cout << "Partial Order Constraints:\n";
    for (int i = 0; i < 8; i++) {
        int u = edges[i][0], v = edges[i][1];
        adj[u].push_back(v);
        indeg[v]++;
        cout << "  " << tasks[u] << " -> " << tasks[v] << "\n";
    }

    queue<int> q;
    for (int i = 0; i < N; i++) if (indeg[i] == 0) q.push(i);

    cout << "\nExecution Plan:\n";
    int step = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u != 0 && u != 6) cout << step++ << ". " << tasks[u] << "\n";
        for (int v : adj[u]) {
            indeg[v]--;
            if (indeg[v] == 0) q.push(v);
        }
    }
    return 0;
}
