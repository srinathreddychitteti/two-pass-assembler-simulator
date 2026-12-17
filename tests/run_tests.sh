#!/bin/sh
# End-to-end tests: assemble example programs, run them, check the results.
set -u
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
failures=0

pass() { echo "PASS: $1"; }
fail() { echo "FAIL: $1"; failures=$((failures + 1)); }

# expect_run NAME PROGRAM TEXT: program assembles, runs and prints TEXT.
expect_run() {
    if ./assembler "$2" "$tmp/out.obj" >/dev/null &&
       ./simulator "$tmp/out.obj" >"$tmp/run.txt" &&
       grep -q "$3" "$tmp/run.txt"; then
        pass "$1"
    else
        fail "$1"; cat "$tmp/run.txt" 2>/dev/null
    fi
}

# expect_error NAME SOURCE TEXT: assembling SOURCE fails with TEXT.
expect_error() {
    printf '%s\n' "$2" >"$tmp/bad.asm"
    if ./assembler "$tmp/bad.asm" "$tmp/bad.obj" >/dev/null 2>"$tmp/err.txt"; then
        fail "$1 (assembler accepted invalid input)"
    elif grep -q "$3" "$tmp/err.txt"; then
        pass "$1"
    else
        fail "$1"; cat "$tmp/err.txt"
    fi
}

expect_run "countdown halts with R0=0" examples/countdown.asm "Registers: R0=0 R1=1 "
expect_run "countdown prints halt" examples/countdown.asm "Program halted."
expect_run "sum stores and loads 15" examples/sum.asm "Registers: R0=0 R1=1 R2=15 R3=15 "

expect_error "undefined label" "MOV R0, 1
JMP NOWHERE" ":2: undefined label 'NOWHERE'"
expect_error "invalid register" "MOV R9, 1" ":1: invalid register 'R9'"
expect_error "address out of range" "STORE R0, 300" "out of range"
expect_error "bad immediate" "MOV R0, five" "invalid immediate value"
expect_error "unknown opcode" "MUL R0, R1" "unknown opcode 'MUL'"
expect_error "duplicate label" "A:
HLT
A:" "duplicate label 'A'"

if [ "$failures" -eq 0 ]; then
    echo "All tests passed."
else
    echo "$failures test(s) failed."
    exit 1
fi
