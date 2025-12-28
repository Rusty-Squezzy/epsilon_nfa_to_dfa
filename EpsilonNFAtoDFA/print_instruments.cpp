#include "print_instruments.h"
#include <iostream>
#include <string>

using namespace std;

void printSet(const set<int>& s) {
    cout << "{ ";
    for (int state : s) cout << state << " ";
    cout << "}";
}

void printNFATable(NFA& nfa) {
    cout << "\nтаблица переходов исходного НКА:\n";

    set<int> all_states;
    all_states.insert(nfa.start_state);
    for (int f : nfa.final_states) all_states.insert(f);
    for (auto const& kv : nfa.transitions) {
        all_states.insert(kv.first);
        for (auto const& edge : kv.second) all_states.insert(edge.second);
    }

    cout << "состояние\t| eps\t";
    for (char c : nfa.alphabet) cout << "| " << c << "\t";
    cout << endl << "----------------------------------------------" << endl;

    for (int s : all_states) {
        string label = "";
        if (s == nfa.start_state) label += "->";
        if (nfa.final_states.count(s)) label += "*";
        label += to_string(s);

        cout << label << "\t";

        vector<int> eps_dests;
        if (nfa.transitions.count(s)) {
            for (auto& edge : nfa.transitions[s]) {
                if (edge.first == '$') eps_dests.push_back(edge.second);
            }
        }
        if (eps_dests.empty()) cout << "| -\t";
        else {
            cout << "| ";
            for (size_t i = 0; i < eps_dests.size(); i++) cout << eps_dests[i] << (i < eps_dests.size() - 1 ? "," : "");
            cout << "\t";
        }

        for (char c : nfa.alphabet) {
            vector<int> dests;
            if (nfa.transitions.count(s)) {
                for (auto& edge : nfa.transitions[s]) {
                    if (edge.first == c) dests.push_back(edge.second);
                }
            }
            if (dests.empty()) cout << "| -\t";
            else {
                cout << "| ";
                for (size_t i = 0; i < dests.size(); i++) cout << dests[i] << (i < dests.size() - 1 ? "," : "");
                cout << "\t";
            }
        }
        cout << endl;
    }
    cout << "----------------------------------------------\n\n\n";
}