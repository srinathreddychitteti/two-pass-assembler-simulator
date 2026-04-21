#include "common.h"
using namespace std;

int main() {
    ifstream fin("output.obj");
    if (!fin) {
        cerr << "Could not open output.obj\n";
        return 1;
    }

    vector<Instruction> program;
    string opcode;
    int op1, op2;

    while (fin >> opcode >> op1 >> op2) {
        program.push_back({opcode, op1, op2});
    }

    int reg[8] = {0};
    int memory[256] = {0};
    int pc = 0;

    while (pc >= 0 && pc < (int)program.size()) {
        Instruction inst = program[pc];

        cout << "PC=" << pc << " | " << inst.opcode
             << " " << inst.op1 << " " << inst.op2 << "\n";

        if (inst.opcode == "MOV") {
            reg[inst.op1] = inst.op2;
            pc++;
        } else if (inst.opcode == "ADD") {
            reg[inst.op1] += reg[inst.op2];
            pc++;
        } else if (inst.opcode == "SUB") {
            reg[inst.op1] -= reg[inst.op2];
            pc++;
        } else if (inst.opcode == "LOAD") {
            reg[inst.op1] = memory[inst.op2];
            pc++;
        } else if (inst.opcode == "STORE") {
            memory[inst.op2] = reg[inst.op1];
            pc++;
        } else if (inst.opcode == "JMP") {
            pc = inst.op1;
        } else if (inst.opcode == "JNZ") {
            if (reg[inst.op1] != 0) pc = inst.op2;
            else pc++;
        } else if (inst.opcode == "HLT") {
            cout << "Program halted.\n";
            break;
        } else {
            cerr << "Unknown opcode at runtime: " << inst.opcode << "\n";
            return 1;
        }

        cout << "Registers: ";
        for (int i = 0; i < 8; i++) cout << "R" << i << "=" << reg[i] << " ";
        cout << "\n\n";
    }

    return 0;
}