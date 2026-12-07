// Problem 10: Smart Home Assistant using Goal Stack Planning
#include <bits/stdc++.h>
using namespace std;

struct Action {
    string name;
    vector<string> pre, add, del;
};

int main() {
    set<string> state = {"PowerOn", "Lights(OFF)", "AC(OFF)", "Door(Locked)", "Curtains(Closed)"};
    vector<string> goals = {"Lights(ON)", "AC(ON)", "Door(Unlocked)", "Curtains(Opened)"};

    vector<Action> actions = {
        {"SwitchOnLights", {"PowerOn", "Lights(OFF)"}, {"Lights(ON)"}, {"Lights(OFF)"}},
        {"SwitchOnAC", {"PowerOn", "AC(OFF)"}, {"AC(ON)"}, {"AC(OFF)"}},
        {"UnlockDoor", {"Door(Locked)"}, {"Door(Unlocked)"}, {"Door(Locked)"}},
        {"OpenCurtains", {"Curtains(Closed)"}, {"Curtains(Opened)"}, {"Curtains(Closed)"}}
    };

    stack<string> gst;
    for (int i = goals.size() - 1; i >= 0; i--) gst.push(goals[i]);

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
            for (string a : actions[i].add) {
                if (a == top) {
                    gst.push(actions[i].name);
                    for (string p : actions[i].pre) if (!state.count(p)) gst.push(p);
                    break;
                }
            }
        }
    }

    cout << "Smart Home Plan:\n";
    for (int i = 0; i < (int)plan.size(); i++) cout << i + 1 << ". " << plan[i] << "\n";
    return 0;
}
