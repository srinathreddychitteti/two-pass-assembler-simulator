#include "common.h"
using namespace std;

// Guards against hand-edited or corrupt object files.
bool validRegister(int r) { return r >= 0 && r < NUM_REGISTERS; }
bool validAddress(int a) { return a >= 0 && a < MEMORY_SIZE; }

int main(int argc, char* argv[]) {
    const string objectPath = argc > 1 ? argv[1] : "output.obj";
    // Stop runaway programs (e.g. an infinite JMP loop).
    const long maxSteps = 1000000;

    ifstream fin(objectPath);
    if (!fin) {
        cerr << "Could not open " << objectPath << "\n";
        return 1;
    }

    vector<Instruction> program;
    string opcode;
    int op1, op2;

    while (fin >> opcode >> op1 >> op2) {
        program.push_back({opcode, op1, op2});
    }

    int reg[NUM_REGISTERS] = {0};
    int memory[MEMORY_SIZE] = {0};
    int pc = 0;
    long steps = 0;

    while (pc >= 0 && pc < (int)program.size()) {
        if (++steps > maxSteps) {
            cerr << "Stopped after " << maxSteps << " steps: possible infinite loop.\n";
            return 1;
        }
        Instruction inst = program[pc];

        const bool needsReg1 = inst.opcode != "JMP" && inst.opcode != "HLT";
        const bool needsReg2 = inst.opcode == "ADD" || inst.opcode == "SUB";
        const bool needsAddr = inst.opcode == "LOAD" || inst.opcode == "STORE";
        if ((needsReg1 && !validRegister(inst.op1)) ||
            (needsReg2 && !validRegister(inst.op2)) ||
            (needsAddr && !validAddress(inst.op2))) {
            cerr << "Invalid operand at PC=" << pc << ": " << inst.opcode << " "
                 << inst.op1 << " " << inst.op2 << "\n";
            return 1;
        }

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
        for (int i = 0; i < NUM_REGISTERS; i++) cout << "R" << i << "=" << reg[i] << " ";
        cout << "\n\n";
    }

    return 0;
}