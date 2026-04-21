#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <string>
#include <algorithm>

struct Instruction {
    std::string opcode;
    int op1;
    int op2;
};

inline std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

inline std::vector<std::string> split(const std::string& s, char delim) {
    std::vector<std::string> result;
    std::stringstream ss(s);
    std::string token;
    while (getline(ss, token, delim)) {
        result.push_back(trim(token));
    }
    return result;
}

inline int regNumber(const std::string& reg) {
    if (reg.size() != 2 || reg[0] != 'R') return -1;
    return reg[1] - '0';
}

#endif