; Add 5 + 4 + 3 + 2 + 1 into R2, store the total at address 10,
; then load it back into R3.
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
