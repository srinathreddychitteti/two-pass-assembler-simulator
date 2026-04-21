#include "common.h"
using namespace std;

bool isLabel(const string& line) {
    return !line.empty() && line.back() == ':';
}

Instruction parseInstruction(
    const string& line,
    const unordered_map<string, int>& symbolTable
) {
    string cleaned = line;
    replace(cleaned.begin(), cleaned.end(), ',', ' ');
    stringstream ss(cleaned);

    string opcode, a, b;
    ss >> opcode >> a >> b;

    Instruction inst{opcode, -1, -1};

    if (opcode == "MOV") {
        inst.op1 = regNumber(a);
        inst.op2 = stoi(b);
    } else if (opcode == "ADD" || opcode == "SUB") {
        inst.op1 = regNumber(a);
        inst.op2 = regNumber(b);
    } else if (opcode == "LOAD" || opcode == "STORE") {
        inst.op1 = regNumber(a);
        inst.op2 = stoi(b);
    } else if (opcode == "JMP") {
        inst.op1 = symbolTable.at(a);
    } else if (opcode == "JNZ") {
        inst.op1 = regNumber(a);
        inst.op2 = symbolTable.at(b);
    } else if (opcode == "HLT") {
        // no operands
    } else {
        throw runtime_error("Unknown opcode: " + opcode);
    }

    return inst;
}

int main() {
    ifstream fin("input.asm");
    ofstream fout("output.obj");

    if (!fin) {
        cerr << "Could not open input.asm\n";
        return 1;
    }

    vector<string> lines;
    unordered_map<string, int> symbolTable;
    string line;
    int address = 0;

    // Pass 1
    while (getline(fin, line)) {
        line = trim(line);

        if (line.empty()) continue;

        size_t commentPos = line.find(';');
        if (commentPos != string::npos) {
            line = trim(line.substr(0, commentPos));
        }
        if (line.empty()) continue;

        lines.push_back(line);

        if (isLabel(line)) {
            string label = line.substr(0, line.size() - 1);
            symbolTable[label] = address;
        } else {
            address++;
        }
    }

    // Pass 2
    for (const string& raw : lines) {
        if (isLabel(raw)) continue;

        Instruction inst = parseInstruction(raw, symbolTable);
        fout << inst.opcode << " " << inst.op1 << " " << inst.op2 << "\n";
    }

    cout << "Assembly successful. Output written to output.obj\n";
    cout << "\nSymbol Table:\n";
    for (const auto& [label, addr] : symbolTable) {
        cout << label << " -> " << addr << "\n";
    }

    return 0;
}