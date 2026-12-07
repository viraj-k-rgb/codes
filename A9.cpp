// Problem 9: Automated Warehouse Robot using Goal Stack Planning
#include <bits/stdc++.h>
using namespace std;

struct Action {
    string name;
    vector<string> pre, add, del;
};

int main() {
    set<string> state = {"RobotAt(Home)", "PackageAt(StorageA)", "HandEmpty"};
    vector<string> goals = {"PackageOn(Vehicle)", "RobotAt(LoadingArea)"};

    vector<Action> actions = {
        {"Move(Home, StorageA)", {"RobotAt(Home)"}, {"RobotAt(StorageA)"}, {"RobotAt(Home)"}},
        {"PickUp(Package, StorageA)", {"RobotAt(StorageA)", "PackageAt(StorageA)", "HandEmpty"}, {"Holding(Package)"}, {"PackageAt(StorageA)", "HandEmpty"}},
        {"Move(StorageA, LoadingArea)", {"RobotAt(StorageA)"}, {"RobotAt(LoadingArea)"}, {"RobotAt(StorageA)"}},
        {"PlaceOn(Package, Vehicle)", {"RobotAt(LoadingArea)", "Holding(Package)"}, {"PackageOn(Vehicle)", "HandEmpty"}, {"Holding(Package)"}}
    };

    stack<string> gst;
    for (int i = 0; i < (int)goals.size(); i++) gst.push(goals[i]);

    vector<string> plan;
    int steps = 0;
    while (!gst.empty() && steps++ < 50) {
        string top = gst.top(); gst.pop();

        bool isAct = false;
        for (int i = 0; i < (int)actions.size(); i++) {
            if (actions[i].name == top) {
                isAct = true;
                bool ok = true;
                for (string p : actions[i].pre) if (!state.count(p)) ok = false;
                if (ok) {
                    for (string d : actions[i].del) state.erase(d);
                    for (string a : actions[i].add) state.insert(a);
                    plan.push_back(actions[i].name);
                }
                break;
            }
        }
        if (isAct || state.count(top)) continue;

        for (int i = 0; i < (int)actions.size(); i++) {
            bool adds = false;
            for (string a : actions[i].add) if (a == top) adds = true;
            if (adds) {
                gst.push(actions[i].name);
                for (string p : actions[i].pre) if (!state.count(p)) gst.push(p);
                break;
            }
        }
    }

    cout << "Action Plan:\n";
    for (int i = 0; i < (int)plan.size(); i++) cout << i + 1 << ". " << plan[i] << "\n";
    return 0;
}
