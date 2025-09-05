;
; The code given to you here implements the histogram calculation that 
; we developed in class.  In programming lab, we will add code that
; prints a number in hexadecimal to the monitor.
;
; Your assignment for this program is to combine these two pieces of 
; code to print the histogram to the monitor.
;
; If you finish your program, 
;    ** commit a working version to your repository  **
;    ** (and make a note of the repository version)! **


	.ORIG	x3000		; starting address is x3000


;
; Count the occurrences of each letter (A to Z) in an ASCII string 
; terminated by a NUL character.  Lower case and upper case should 
; be counted together, and a count also kept of all non-alphabetic 
; characters (not counting the terminal NUL).
;
; The string starts at x4000.
;
; The resulting histogram (which will NOT be initialized in advance) 
; should be stored starting at x3F00, with the non-alphabetic count 
; at x3F00, and the count for each letter in x3F01 (A) through x3F1A (Z).
;
; table of register use in this part of the code
;    R0 holds a pointer to the histogram (x3F00)
;    R1 holds a pointer to the current position in the string
;       and as the loop count during histogram initialization
;    R2 holds the current character being counted
;       and is also used to point to the histogram entry
;    R3 holds the additive inverse of ASCII '@' (xFFC0)
;    R4 holds the difference between ASCII '@' and 'Z' (xFFE6)
;    R5 holds the difference between ASCII '@' and '`' (xFFE0)
;    R6 is used as a temporary register
;

	LD R0,HIST_ADDR      	; point R0 to the start of the histogram
	
	; fill the histogram with zeroes 
	AND R6,R6,#0		; put a zero into R6
	LD R1,NUM_BINS		; initialize loop count to 27
	ADD R2,R0,#0		; copy start of histogram into R2

	; loop to fill histogram starts here
HFLOOP	STR R6,R2,#0		; write a zero into histogram
	ADD R2,R2,#1		; point to next histogram entry
	ADD R1,R1,#-1		; decrement loop count
	BRp HFLOOP		; continue until loop count reaches zero

	; initialize R1, R3, R4, and R5 from memory
	LD R3,NEG_AT		; set R3 to additive inverse of ASCII '@'
	LD R4,AT_MIN_Z		; set R4 to difference between ASCII '@' and 'Z'
	LD R5,AT_MIN_BQ		; set R5 to difference between ASCII '@' and '`'
	LD R1,STR_START		; point R1 to start of string

	; the counting loop starts here
COUNTLOOP
	LDR R2,R1,#0		; read the next character from the string
	BRz PRINT_HIST		; found the end of the string

	ADD R2,R2,R3		; subtract '@' from the character
	BRp AT_LEAST_A		; branch if > '@', i.e., >= 'A'
NON_ALPHA
	LDR R6,R0,#0		; load the non-alpha count
	ADD R6,R6,#1		; add one to it
	STR R6,R0,#0		; store the new non-alpha count
	BRnzp GET_NEXT		; branch to end of conditional structure
AT_LEAST_A
	ADD R6,R2,R4		; compare with 'Z'
	BRp MORE_THAN_Z         ; branch if > 'Z'

; note that we no longer need the current character
; so we can reuse R2 for the pointer to the correct
; histogram entry for incrementing
ALPHA	ADD R2,R2,R0		; point to correct histogram entry
	LDR R6,R2,#0		; load the count
	ADD R6,R6,#1		; add one to it
	STR R6,R2,#0		; store the new count
	BRnzp GET_NEXT		; branch to end of conditional structure

; subtracting as below yields the original character minus '`'
MORE_THAN_Z
	ADD R2,R2,R5		; subtract '`' - '@' from the character
	BRnz NON_ALPHA		; if <= '`', i.e., < 'a', go increment non-alpha
	ADD R6,R2,R4		; compare with 'z'
	BRnz ALPHA		; if <= 'z', go increment alpha count
	BRnzp NON_ALPHA		; otherwise, go increment non-alpha

GET_NEXT
	ADD R1,R1,#1		; point to next character in string
	BRnzp COUNTLOOP		; go to start of counting loop



PRINT_HIST

;
;
;    R0 used for printing to display
;    R1 holds counter for splicing singular ASCII value and counter for each respective line
;    R2 holds value of hex. value (0-F)
;    R3 holds histogram pointer
;    R4 holds bin counter
;    R5 holds label pointer
;    R6 as temporary register, primarily for MSB check and current bin value


SAVE
        ST R1, PRISAVE_R1	; save R1
        ST R2, PRISAVE_R2	; save R2
        ST R3, PRISAVE_R3	; save R3
	ST R4, PRISAVE_R4	; save R4
	ST R5, PRISAVE_R5	; save R5
	ST R6, PRISAVE_R6	; save R6
        ST R0, PRISAVE_R0	; save R0

	LD  R4, NUM_BINS	; set R4 to #27
	LD  R5, A_MIN_TEN       ; load R5 with ASCII '@'
        ADD R5, R5, #9          ;
	ADD R0, R5, #0		; Load R0 with label to print
	LD  R3, HIST_ADDR       ; load value of histogram into R3
	BRnzp PRINT_LABEL

LABEL_LOOP
        ADD R4, R4, #-1         ; decrement bin counter
	BRz RESTORE

PRINT_LABEL
	ADD R0, R5, #0		; load R0 with label to print
	OUT			; print label
	LD R0, SPACE
	OUT			; print space

	ADD R5, R5, #1          ; increment label pointer
	AND R1, R1, #0		; initialize R4
	ADD R1, R1, #4		; to #4
	ST  R1, OUTCOUNT	; store current count for line in memory
	LDR R6, R3, #0		; update R6 with current histogram value

NUMLOOP_INIT
        AND R2, R2, #0		; intialize digit to 2
        ADD R1, R2, #0 		; intialize counter
        ADD R1, R1, #4		; with number 4
	ADD R6, R6, #0		; Check MSB

; prints hexadecimal numbers
MSB_CHECK
        BRn ADD_ONE     	; check MSB of hex. number

ADD_ZERO
	BRnzp CONLOOP

ADD_ONE
	ADD R2, R2, #1          ; add 1 to digit

CONLOOP
        ADD R1, R1, #-1 	; decrement counter by 1
        BRz PREP_PRINT          ; branch to print when counter is 0
	ADD R2, R2, R2          ; shift digit
        ADD R6, R6, R6  	; look at next MSB
        BR  MSB_CHECK

PREP_PRINT
        ADD  R1, R2,  #-9 	; Check if digit <= 9
        BRnz NUMBER		; Branch if it is a number 0-9
        LD R1, A_MIN_TEN	; load R1 with ASCII value 'A' - #10
        ADD R0, R2, R1		; calculate letter and load into R0
        BR PRINT_NUM

NUMBER
        LD R1, ASCII_ZERO
        ADD R0, R2, R1

PRINT_NUM
	OUT
	ADD R6, R6, R6          ; prepare for next MSB, ensure next bit to read is at bits[15-12]
	LD R1, OUTCOUNT
	ADD R1, R1, #-1		; decrement outercounter by 1
	ST R1, OUTCOUNT         ; store count for number length
	BRp NUMLOOP_INIT
	LD R0, NEW_LINE		; load R0 with line feed
	OUT			; print new line
	ADD R3, R3, #1		; point to next histogram bin
	BRnzp LABEL_LOOP

RESTORE

        LD R1, PRISAVE_R1
        LD R2, PRISAVE_R2
        LD R3, PRISAVE_R3
        LD R3, PRISAVE_R4
        LD R5, PRISAVE_R5
	LD R6, PRISAVE_R6
        LD R0, PRISAVE_R0

	BRnzp DONE


; The approach used to implement the code was to break the "print histogram" command
; into three distinct parts. A "print label" that would print the corresponding
; character followed by a space, "print number" which would print hexadecimal number,
; as well as a calculator reponsible for determing the
; specific hexadecimal value in a given bin.



DONE	HALT			; done


; the data needed by the program
NUM_BINS	.FILL #27	; 27 loop iterations
NEG_AT		.FILL xFFC0	; the additive inverse of ASCII '@'
AT_MIN_Z	.FILL xFFE6	; the difference between ASCII '@' and 'Z'
AT_MIN_BQ	.FILL xFFE0	; the difference between ASCII '@' and '`'
HIST_ADDR	.FILL x3F00     ; histogram starting address
STR_START	.FILL x4000	; string starting address



ASCII_ZERO      .FILL x0030	; ASCII '0'
A_MIN_TEN       .FILL x0037	; ASCII 'A' - #10
NUM_16	        .FILL x0010
NEW_LINE	.FILL x000A	; ASCII line feeder
SPACE		.FILL x0020	; ASCII space
OUTCOUNT	.BLKW #1	; space for storing outer counter
PRISAVE_R1      .BLKW #1
PRISAVE_R2      .BLKW #1
PRISAVE_R3      .BLKW #1
PRISAVE_R4      .BLKW #1
PRISAVE_R5      .BLKW #1
PRISAVE_R6	.BLKW #1
PRISAVE_R0      .BLKW #1



; for testing, you can use the lines below to include the string in this
; program...
; STR_START		.FILL STRING	; string starting address
; STRING		.STRINGZ "This is a test of the counting frequency code.  AbCd...WxYz."



	; the directive below tells the assembler that the program is done
	; (so do not write any code below it!)

	.END
