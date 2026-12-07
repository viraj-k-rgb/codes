// Problem 11: Hospital Patient Admission using Goal Stack Planning
#include <bits/stdc++.h>
using namespace std;

struct Action {
    string name;
    vector<string> pre, add, del;
};

int main() {
    set<string> state = {"PatientArrived", "BedAvailable"};
    vector<string> goals = {"AdmissionConfirmed"};

    vector<Action> actions = {
        {"Registration", {"PatientArrived"}, {"Registered"}, {}},
        {"MedicalExamination", {"Registered"}, {"Examined"}, {}},
        {"BedAllocation", {"Examined", "BedAvailable"}, {"BedAllocated"}, {"BedAvailable"}},
        {"AdmissionConfirmation", {"Registered", "Examined", "BedAllocated"}, {"AdmissionConfirmed"}, {}}
    };

    stack<string> gst;
    gst.push("AdmissionConfirmed");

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
                for (int j = actions[i].pre.size() - 1; j >= 0; j--) {
                    if (!state.count(actions[i].pre[j])) gst.push(actions[i].pre[j]);
                }
                break;
            }
        }
    }

    cout << "Patient Admission Sequence:\n";
    for (int i = 0; i < (int)plan.size(); i++) cout << i + 1 << ". " << plan[i] << "\n";
    return 0;
}
