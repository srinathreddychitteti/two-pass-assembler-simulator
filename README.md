# Two-Pass Assembler and Simulator (C++)

[![CI](https://github.com/srinathreddychitteti/two-pass-assembler-simulator/actions/workflows/ci.yml/badge.svg)](https://github.com/srinathreddychitteti/two-pass-assembler-simulator/actions/workflows/ci.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue)
[![License: MIT](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

A two-pass assembler and an instruction-level simulator for a small RISC-like instruction set. It demonstrates core ideas from compiler design and computer architecture: symbol resolution, instruction translation and the fetch–decode–execute cycle.

## Features

- **Two-pass assembly**
  - **Pass 1** strips comments and builds the symbol table (label → instruction address).
  - **Pass 2** translates each instruction into an object-file line, resolving labels.
- **Simulator**
  - 8 general-purpose registers (`R0`–`R7`) and 256 words of memory
  - Program-counter-driven execution with a register trace after every step
  - Stops runaway programs after one million steps
- **Helpful errors:** undefined or duplicate labels, invalid registers, out-of-range addresses and malformed numbers are reported as `file:line: message`.

## Instruction set

| Instruction | Example | Effect |
|---|---|---|
| `MOV Rd, imm` | `MOV R0, 5` | `Rd ← imm` |
| `ADD Rd, Rs` | `ADD R2, R0` | `Rd ← Rd + Rs` |
| `SUB Rd, Rs` | `SUB R0, R1` | `Rd ← Rd − Rs` |
| `LOAD Rd, addr` | `LOAD R3, 10` | `Rd ← memory[addr]` |
| `STORE Rs, addr` | `STORE R2, 10` | `memory[addr] ← Rs` |
| `JMP label` | `JMP LOOP` | jump to `label` |
| `JNZ Rs, label` | `JNZ R0, LOOP` | jump to `label` if `Rs ≠ 0` |
| `HLT` | `HLT` | stop execution |

Labels end with a colon on their own line (`LOOP:`). Comments start with `;`.

## Build and run

Requires a C++17 compiler (g++ or clang++) and `make`.

```bash
make                                   # builds ./assembler and ./simulator
make run                               # assembles and runs examples/countdown.asm
make run PROGRAM=examples/sum.asm      # any other program
```

Or run the two stages yourself:

```bash
./assembler examples/sum.asm output.obj
./simulator output.obj
```

Without arguments, the assembler reads `input.asm` and writes `output.obj`, and the simulator reads `output.obj`.

<details>
<summary>Building without make</summary>

```bash
g++ -std=c++17 -O2 -o assembler assembler.cpp
g++ -std=c++17 -O2 -o simulator simulator.cpp
```
</details>

## Example

`examples/sum.asm` adds 5 + 4 + 3 + 2 + 1, stores the total in memory, and then loads it back:

```asm
MOV R0, 5      ; counter
MOV R1, 1      ; step
MOV R2, 0      ; running total
LOOP:
ADD R2, R0
SUB R0, R1
JNZ R0, LOOP
STORE R2, 10
LOAD R3, 10
HLT
```

Output (trimmed):

```
Assembly successful. Output written to output.obj

Symbol Table:
LOOP -> 3

PC=0 | MOV 0 5
Registers: R0=5 R1=0 R2=0 R3=0 R4=0 R5=0 R6=0 R7=0
...
PC=7 | LOAD 3 10
Registers: R0=0 R1=1 R2=15 R3=15 R4=0 R5=0 R6=0 R7=0

PC=8 | HLT -1 -1
Program halted.
```

An error example:

```
$ ./assembler bad.asm
bad.asm:2: undefined label 'NOWHERE'
```

## Tests

```bash
make test
```

This runs both example programs and checks their final register state. It also checks each assembler error message. CI runs it with g++ and clang++.

## Project structure

```
├── assembler.cpp        # two-pass assembler
├── simulator.cpp        # instruction-level simulator
├── common.h             # shared types, limits and helpers
├── examples/
│   ├── countdown.asm    # counts R0 down from 5 to 0
│   └── sum.asm          # uses every instruction
├── tests/run_tests.sh   # end-to-end tests
└── Makefile
```

## Concepts covered

- Two-pass assembler design, symbol tables and label resolution
- Instruction encoding and operand validation
- Fetch–decode–execute cycle, program counter and control flow
- Register and memory abstraction

## Future improvements

- More instructions (`MUL`, `DIV`, `CMP`, conditional branches)
- Binary instruction encoding
- Interactive debugger with breakpoints and single-stepping

## License

[MIT](LICENSE) © Srinath Reddy Chitteti
