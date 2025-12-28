#pragma once

#include "nfa.h"
#include <set>

void solve(NFA& nfa);

std::set<int> get_epsilon_closure(const std::set<int>& T, NFA& nfa);
std::set<int> move(const std::set<int>& T, char symbol, NFA& nfa);