
# Two-Pass Assembler and Simulator (C++)

## Overview
This project implements a two-pass assembler and an instruction-level simulator for a custom RISC-like Instruction Set Architecture (ISA). It demonstrates core concepts from compiler design and computer architecture, including symbol resolution, instruction translation, and execution simulation.

---

## Features

- Two-pass assembly process:
  - **Pass 1:** Builds symbol table (label → instruction address)
  - **Pass 2:** Translates assembly into machine-level instructions
- Instruction-level simulator:
  - 8 general-purpose registers (R0–R7)
  - Memory model (size 256)
  - Program Counter (PC) based execution
- Supported instructions:
  - Arithmetic: `ADD`, `SUB`
  - Data movement: `MOV`, `LOAD`, `STORE`
  - Control flow: `JMP`, `JNZ`
  - Termination: `HLT`
- Step-by-step execution with register state tracing

---

## Project Structure

```

assembler_project/
├── assembler.cpp
├── simulator.cpp
├── common.h
├── input.asm
├── output.obj
├── README.md

```

---

## Sample Input (`input.asm`)

```

START:
MOV R0, 5
MOV R1, 1
LOOP:
SUB R0, R1
JNZ R0, LOOP
HLT

```

---

## How to Run

### Compile
```

g++ assembler.cpp -o assembler
g++ simulator.cpp -o simulator

```

### Execute
```

./assembler
./simulator

```

---

## Example Output

```

PC=0 | MOV 0 5
Registers: R0=5 R1=0 R2=0 R3=0 R4=0 R5=0 R6=0 R7=0

PC=1 | MOV 1 1
Registers: R0=5 R1=1 R2=0 R3=0 R4=0 R5=0 R6=0 R7=0

...
Program halted.

```

---

## Concepts Covered

- Two-pass assembler design
- Symbol table and label resolution
- Instruction encoding and translation
- Fetch–Decode–Execute cycle
- Program Counter and control flow handling
- Register and memory abstraction

---

## Future Improvements

- Add more instructions (e.g., `MUL`, `DIV`)
- Improve error handling and input validation
- Support binary instruction encoding
- Add debugging features (breakpoints, step mode)

---

## Author

**Srinath Reddy Chitteti**
```