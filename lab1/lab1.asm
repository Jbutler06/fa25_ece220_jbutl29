.ORIG x3000
INIT
        AND R2, R2, #0
        ADD R3, R2, #0
        ADD R3, R3, #4
        LD R1, REG

LOOP
        BRzp CONLOOP
        ADD R2, R2, #1

CONLOOP
        ADD R3, R3, #-1
        BRz DONE
        ADD R2, R2, R2
        ADD R1, R1, R1
        BR LOOP

DONE    HALT
REG  .FILL xD000
.END 

