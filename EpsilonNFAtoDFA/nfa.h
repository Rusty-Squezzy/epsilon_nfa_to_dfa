#pragma once

#include <set>
#include <map>
#include <vector>
#include <string>

struct NFA {
    int start_state;
    std::set<int> final_states;
    std::map<int, std::vector<std::pair<char, int>>> transitions;
    std::set<char> alphabet;
};