#include "tests.h"
#include "nfa.h"
#include "algos.h"
#include <iostream>

using namespace std;

void manualInput() {
    NFA nfa;
    cout << "\nручной ввод автомата" << endl;

    cout << "1. введите алфавит одной строкой (например: ab): ";
    string alpha_str;
    cin >> alpha_str;
    for (char c : alpha_str) nfa.alphabet.insert(c);

    cout << "2. введите номер стартового состояния (обычно 0): ";
    while (!(cin >> nfa.start_state)) {
        cout << "ошибка! введите число: ";
        cin.clear(); cin.ignore(1000, '\n');
    }

    cout << "3. вводите номера финальных состояний по одному\n";
    cout << "(введите -1, чтобы закончить ввод финальных):\n";
    while (true) {
        int f;
        cout << "> ";
        cin >> f;
        if (f == -1) break;
        nfa.final_states.insert(f);
    }
    cout << "финальные состояния приняты\n";

    cout << "4. ввод переходов\n";
    cout << "формат: откуда куда символ\n";
    cout << "пример: 0  1  a\n";
    cout << "для эпсилон-перехода используйте символ $\n";
    cout << "(введите -1 в начале строки, чтобы закончить ввод переходов):\n";

    while (true) {
        int u, v;
        char c;
        
        cout << "> ";
        cin >> u;
        
        if (u == -1) break;

        cin >> v >> c;

        bool is_eps = (c == '$');
        bool in_alpha = (nfa.alphabet.count(c));

        if (!is_eps && !in_alpha) {
            cout << "предупреждение: символа '" << c << "' нет в алфавите!" << endl;
            cout << "переход всё равно добавлен." << endl;
        }

        nfa.transitions[u].push_back({ c, v });
    }

    cout << "\nготово, хапускаем алгоритм..." << endl;
    solve(nfa);
}

void runTest1() {
    cout << "\nтест 1: ветвление (eps)\n";
    NFA nfa;
    nfa.alphabet = { 'a', 'b' };
    nfa.start_state = 0;
    nfa.final_states = { 3 };
    nfa.transitions[0].push_back({ '$', 1});
    nfa.transitions[0].push_back({ '$', 2});
    nfa.transitions[1].push_back({ 'a', 3 });
    nfa.transitions[2].push_back({ 'b', 3 });
    solve(nfa);
}

void runTest2() {
    cout << "\nтест 2: (a|b)*abb\n";
    NFA nfa;
    nfa.alphabet = { 'a', 'b' };
    nfa.start_state = 0;
    nfa.final_states = { 4 };
    nfa.transitions[0].push_back({ '$', 1});
    nfa.transitions[1].push_back({ 'a', 1 });
    nfa.transitions[1].push_back({ 'b', 1 });
    nfa.transitions[1].push_back({ 'a', 2 });
    nfa.transitions[2].push_back({ 'b', 3 });
    nfa.transitions[3].push_back({ 'b', 4 });
    solve(nfa);
}

void runTest3() {
    cout << "\nтест 3: цепочка eps\n";
    NFA nfa;
    nfa.alphabet = { 'a' };
    nfa.start_state = 0;
    nfa.final_states = { 3 };
    nfa.transitions[0].push_back({ '$', 1});
    nfa.transitions[1].push_back({ '$', 2});
    nfa.transitions[2].push_back({ 'a', 3 });
    solve(nfa);
}