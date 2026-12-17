#include "common.h"
using namespace std;

bool isLabel(const string& line) {
    return !line.empty() && line.back() == ':';
}

int requireRegister(const string& name) {
    int r = regNumber(name);
    if (r < 0) throw runtime_error("invalid register '" + name + "' (expected R0-R7)");
    return r;
}

int requireInt(const string& text, const string& what) {
    try {
        size_t used = 0;
        int value = stoi(text, &used);
        if (used != text.size()) throw invalid_argument(text);
        return value;
    } catch (const exception&) {
        throw runtime_error("invalid " + what + " '" + text + "'");
    }
}

int requireAddress(const string& text) {
    int addr = requireInt(text, "memory address");
    if (addr < 0 || addr >= MEMORY_SIZE) {
        throw runtime_error("memory address " + text + " out of range (0-" +
                            to_string(MEMORY_SIZE - 1) + ")");
    }
    return addr;
}

int requireLabel(const string& name, const unordered_map<string, int>& symbolTable) {
    auto it = symbolTable.find(name);
    if (it == symbolTable.end()) throw runtime_error("undefined label '" + name + "'");
    return it->second;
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
        inst.op1 = requireRegister(a);
        inst.op2 = requireInt(b, "immediate value");
    } else if (opcode == "ADD" || opcode == "SUB") {
        inst.op1 = requireRegister(a);
        inst.op2 = requireRegister(b);
    } else if (opcode == "LOAD" || opcode == "STORE") {
        inst.op1 = requireRegister(a);
        inst.op2 = requireAddress(b);
    } else if (opcode == "JMP") {
        inst.op1 = requireLabel(a, symbolTable);
    } else if (opcode == "JNZ") {
        inst.op1 = requireRegister(a);
        inst.op2 = requireLabel(b, symbolTable);
    } else if (opcode == "HLT") {
        // no operands
    } else {
        throw runtime_error("unknown opcode '" + opcode + "'");
    }

    return inst;
}

int main(int argc, char* argv[]) {
    const string inputPath = argc > 1 ? argv[1] : "input.asm";
    const string outputPath = argc > 2 ? argv[2] : "output.obj";

    ifstream fin(inputPath);
    if (!fin) {
        cerr << "Could not open " << inputPath << "\n";
        return 1;
    }

    // Each entry keeps the source line number for error messages.
    vector<pair<int, string>> lines;
    unordered_map<string, int> symbolTable;
    string line;
    int address = 0;
    int lineNo = 0;

    // Pass 1: strip comments, record label addresses.
    while (getline(fin, line)) {
        ++lineNo;
        size_t commentPos = line.find(';');
        if (commentPos != string::npos) line = line.substr(0, commentPos);
        line = trim(line);
        if (line.empty()) continue;

        if (isLabel(line)) {
            string label = trim(line.substr(0, line.size() - 1));
            if (symbolTable.count(label)) {
                cerr << inputPath << ":" << lineNo << ": duplicate label '" << label << "'\n";
                return 1;
            }
            symbolTable[label] = address;
        } else {
            lines.emplace_back(lineNo, line);
            address++;
        }
    }

    // Pass 2: translate instructions using the symbol table.
    vector<Instruction> program;
    for (const auto& [num, text] : lines) {
        try {
            program.push_back(parseInstruction(text, symbolTable));
        } catch (const exception& e) {
            cerr << inputPath << ":" << num << ": " << e.what() << "\n";
            return 1;
        }
    }

    ofstream fout(outputPath);
    if (!fout) {
        cerr << "Could not write " << outputPath << "\n";
        return 1;
    }
    for (const Instruction& inst : program) {
        fout << inst.opcode << " " << inst.op1 << " " << inst.op2 << "\n";
    }

    cout << "Assembly successful. Output written to " << outputPath << "\n";
    cout << "\nSymbol Table:\n";
    for (const auto& [label, addr] : symbolTable) {
        cout << label << " -> " << addr << "\n";
    }

    return 0;
}
