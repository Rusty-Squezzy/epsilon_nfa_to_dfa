#include "algos.h"
#include "print_instruments.h"
#include <iostream>
#include <queue>
#include <map>
#include <algorithm>
#include <string>

using namespace std;

set<int> get_epsilon_closure(const set<int>& T, NFA& nfa) {
    set<int> closure = T;
    queue<int> q;
    for (int s : T) q.push(s);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        if (nfa.transitions.count(u)) {
            for (auto& edge : nfa.transitions[u]) {
                if (edge.first == '$' && closure.find(edge.second) == closure.end()) {
                    closure.insert(edge.second);
                    q.push(edge.second);
                }
            }
        }
    }
    return closure;
}

set<int> move(const set<int>& T, char symbol, NFA& nfa) {
    set<int> result;
    for (int state : T) {
        if (nfa.transitions.count(state)) {
            for (auto& edge : nfa.transitions[state]) {
                if (edge.first == symbol) {
                    result.insert(edge.second);
                }
            }
        }
    }
    return result;
}

void solve(NFA& nfa) {
    printNFATable(nfa);

    queue<set<int>> Q;
    map<set<int>, int> dfa_states;
    map<int, map<char, int>> dfa_transitions;
    set<int> dfa_final_states;

    set<int> start_closure = get_epsilon_closure({ nfa.start_state }, nfa);
    dfa_states[start_closure] = 0;
    Q.push(start_closure);

    int states_counter = 0;

    cout << "поехали:" << endl;
    cout << "начальное состояние ДКА (0) = " << "eps" << "-замыкание({" << nfa.start_state << "}): ";
    printSet(start_closure); cout << endl;

    while (!Q.empty()) {
        set<int> current_set = Q.front();
        Q.pop();
        int current_id = dfa_states[current_set];

        bool is_final = false;
        for (int s : current_set) {
            if (nfa.final_states.count(s)) {
                is_final = true;
                break;
            }
        }
        if (is_final) dfa_final_states.insert(current_id);

        cout << "\nобрабатываем состояние ДКА: " << current_id << " "; printSet(current_set);
        if (is_final) cout << " (финалка)";
        cout << ":" << endl;

        for (char sym : nfa.alphabet) {
            set<int> m = move(current_set, sym, nfa);
            set<int> next_set = get_epsilon_closure(m, nfa);

            cout << "  буква '" << sym << "': Move->"; printSet(m);
            cout << ", eps-замыкание->"; printSet(next_set);

            if (next_set.empty()) {
                cout << " (тупик(()" << endl;
                continue;
            }

            if (dfa_states.find(next_set) == dfa_states.end()) {
                states_counter++;
                dfa_states[next_set] = states_counter;
                Q.push(next_set);
                cout << " новое состояние: " << states_counter << endl;
            }
            else {
                cout << " в состояние #" << dfa_states[next_set] << endl;
            }

            dfa_transitions[current_id][sym] = dfa_states[next_set];
        }
    }

    cout << "\nрезультат: таблица ДКА" << endl;
    cout << "состояние\t";
    for (char c : nfa.alphabet) cout << "| " << c << "\t";
    cout << endl << "----------------------------------------------" << endl;

    vector<pair<int, set<int>>> sorted_states;
    for (auto const& item : dfa_states) {
        sorted_states.push_back({ item.second, item.first });
    }
    sort(sorted_states.begin(), sorted_states.end());

    for (auto const& item : sorted_states) {
        int id = item.first;
        string label = "";
        if (id == 0) label += "->";
        if (dfa_final_states.count(id)) label += "*";
        label += to_string(id);

        cout << label << "\t";

        for (char c : nfa.alphabet) {
            if (dfa_transitions[id].count(c)) {
                cout << "| " << dfa_transitions[id][c] << "\t";
            }
            else {
                cout << "| -\t";
            }
        }
        cout << endl;
    }
    cout << "(* - финальные, -> - старт)" << endl;
    cout << "----------------------------------------------\n\n\n\n";
}