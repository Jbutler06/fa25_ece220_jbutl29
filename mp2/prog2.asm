;PARTNERS: jbutl29, amart441, mg42
;This program calcuate operation by first taking an input then 1st checking to see if it is an opperand if not it checks numbers next.
;If that fails it will go to print invalid expression and store it R5
;However if it is a valid operand the code will check to see if there is value in the stack and if not it will print inalid epxression.
;If a used does type in a correct expression such as 45+= it will first store 4 and 5 into the stack then
;the code will check the plus subroutine to see if there is underflow/overflow and print invlaide message if there is but if there is not
; it will perform desire operand using pop and pushes and then print the final answer in hex.
;The print hex works by checking to see if the leading bit in one regsiter that stores it in
; is 1 or 0 and depding on which one will then add 1 or 0 to the 2nd register that will contian the 1st 4 bits to print
;This must be done 3 time to conver into hex  and print the other 12 bit stored in the fisrt register.
.ORIG x3000

;your code goes here


NEWCHARACTER
GETC
BRnzp EVALUATE
HALT










;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;R3- value to print in hexadecimal

;This code is from mp 1 and work by shifting 4 bits that stores the value and converting it to ascii and then hex
PRINT_HEX

ST R7,PRINT_SAVER7
ADD R5,R0,#0
AND R4,R4,#0

        ST R5,PRINT_SaveR5
        LD R3, NEG_FOUR
        ST R3, OUTER_COUNTER

OUTER_LOOP
        ST R3, OUTER_COUNTER
        LD R3,NEG_FOUR

EXTRACT_LOOP
        ADD R4,R4,R4
        ADD R5,R5,#0
        BRzp SHIFT
ADD R4,R4,#1

        SHIFT
        ADD R5,R5,R5
        ADD R3,R3,#1
        BRn EXTRACT_LOOP
CONVERT_ASCII
        AND R4,R4,#15
        ADD R4,R4,#-9
        BRnz LESS_THAN_NINE
        ADD R4,R4,#15
        ADD R4,R4,#15
        ADD R4,R4,#15
        ADD R4,R4,#15
        ADD R4,R4,#4
        ADD R0,R4,#0
        OUT
        LD R3,OUTER_COUNTER
        ADD R3,R3,#1
BRn OUTER_LOOP
        BRnzp PRINT_DONE

LESS_THAN_NINE
        ADD R4,R4,#15
        ADD R4,R4,#15
        ADD R4,R4,#15
        ADD R4,R4,#12
        ADD R0,R4,#0

        OUT
        LD R3,OUTER_COUNTER
        ADD R3,R3,#1
        BRn OUTER_LOOP
        BRnzp PRINT_DONE
PRINT_DONE
LD R7,PRINT_SAVER7
        LD R5,PRINT_SaveR5
        RET

PRINT_SAVER7 .BLKW #1
PRINT_SaveR5 .BLKW #1
NEG_FOUR .FILL #-4        
OUTER_COUNTER .FILL #0


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;R0 - character input from keyboard
;R6 - current numerical output
;
;
EVALUATE
      ST R7,EVALUATE_SAVER7
      LD R1,EQUAL_S           ;Stores decimal value of Ascii equal
      LD R2,SPACE_S           ;Stores ascii Value of Ascii Space
      ADD R1, R0, R1          ;Check to see if input is equal to zero.
BRz Equal   ;Jump to Equal
      ADD R2,R0,R2;Check to see if it is a Space
BRz SPACE
BRz NEWCHARACTER        ;Jumps to New Character to receive new input

      LD R1,PLUS_S ;Loads the negative decimal ascii value "+" into R1
      ADD R1,R0,R1 ;Adds R0 and R1 into R1 to not affect value in R0 while still allowing to compare
BRz PLUS_OP        ;Ideally would jump to JSR ADD then go to the Subroutine
      LD R1,MINUS_S           ;Load the negative decimal ascii value "-" into R1
      ADD R1,R0,R1 ;Adds Ro and R1 into R1 to not affect value in R while still allowing to compare
BRz MINUS   ;Ideally would jump to JSR MINUS then go into subroutine
      LD R1,MULTIPLY_S  ;Loads the negative decimal ascii value "*" into R1
      ADD R1,R0,R1;Adds R1 and R0 into R1 to not affect value in R0 but still comparing
BRz Multiply      ;Ideally would jump into JSR MULTIPLY then go to that subroutine
      LD R1,DIVISION_S        ;Loads the negative decimal value of Ascii value "/" into R1
      ADD R1,R0,R1;Adds R1 and R0 into R1 to not affect value in R0 while still comparing
BRz DIVISION      ;Ideally JUMPS to JSR DIVISON then goes into the subroutine.
      LD R1,EXPONENT_S  ;Loads the negative Decimal ascii Value "^" into R1
      ADD R1,R0,R1;Adds R0 and R1 into R1 to not affect value in R0 and still compare
BRz POWER   ;Ideally goes to JSR POWER where it will go the subroutine
LD R1, NEGATIVE_NINE
ADD R1, R0, R1
BRnz PRINT
BRnzp PRINT_INVALID_MESSAGE
PRINT
      OUT   ;Print the current number in R0 to show equation
      LD R4,NEGATIVE_ZERO     ;LD negative decimal value of ascii zero into R4
      ADD R0,R0,R4;Add R4 and R0 to convert from ascii back to a normal Decimal
      JSR PUSH    
      BRnzp NEWCHARACTER


SPACE
      OUT
BRnzp NEWCHARACTER
EQUAL_S     .FILL #-61  ;Contians equal ascii
SPACE_S     .FILL #-32  ;contains space ascii
PLUS_S            .FILL #-43  ;contians Plus ascii
MINUS_S     .FILL #-45  ;Contaisn minus ascii
MULTIPLY_S  .FILL #-42  ;contians multipy ascii
DIVISION_S  .FILL #-47  ;contians division ascii
EXPONENT_S        .FILL #-94  ;contians exponent ascii
NEGATIVE_ZERO     .FILL #-48  ; contians zero ascii
NEGATIVE_NINE     .FILL #-57  ;contians negative nine ascii
EVALUATE_SAVER7 .BLKW #1      ;saves PC

PLUS_OP     ;Goes into plus subroutine
      OUT
      JSR PLUS
      AND R5,R5,#0
      ADD R5,R0,#0

      
      BRnzp NEWCHARACTER ;Always jump back to get new input

MINUS ;goes into minus subroutine
      OUT
      JSR MIN
      AND R5,R5,#0
      ADD R5,R0,#0
      BRnzp NEWCHARACTER ;Always jump back to get new input

MULTIPLY    ;goes to multipy subroutine

      OUT
      JSR MUL
      AND R5,R0,#0
      ADD R5,R0,#0
      BRnzp NEWCHARACTER

DIVISION    ;goes to division multiply
      OUT
      JSR DIV
      AND R5,R0,#0
      ADD R5,R0,#0
      BRnzp NEWCHARACTER

POWER ;goes to power subroutine
      OUT
      JSR EXP
      AND R5,R0,#0
      ADD R5,R0,#0
      BRnzp NEWCHARACTER

EQUAL  ;prints equal then goes into equal Subroutine
      LD R0,EQUAL_SIGN
      OUT
      JSR POP
      ADD R5,R5,#0
      BRp PRINT_INVALID_MESSAGE
      JSR PRINT_HEX
HALT

PRINT_INVALID_MESSAGE   ; Prints invalid message by laoding mem of mem of invalid m then put
LEA R5, INVALID_M
LEA R0, INVALID_M
PUTS

HALT



; OPERATION SUBROTINES
;your code goes here


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;input R3, R4
;out R0
PLUS: 
;your code goes here
      ST R7,PLUS_SAVER7       ;stores pc
      ST R1, PLUS_SAVER1 ;stores r1
      ST R2, PLUS_SAVER2 ;save popped value of R2
      AND R5,R5, #0     ;clear r5
      JSR POP     ; pop 1st value into r1
      ADD R5,R5, #0     ; chek for overflow
      BRp PRINT_INVALID_MESSAGE
      ADD R1,R0,#0      ; store R0 in R1
      JSR POP     ; Pop 2nd value into R2
      ADD R5,R5,#0      ;checks for overflow
      BRp PRINT_INVALID_MESSAGE     
      ADD R2,R0,#0      ;load R0 into R2
      ADD R0,R1,R2      ; add R1 and R2
      JSR PUSH          ;store new some into stack

      LD R2, PLUS_SAVER2 ;Resore regsier
      LD R1, PLUS_SAVER1 ;restore register
      LD R7, PLUS_SAVER7 ; retsore pc
      RET
      ;Used to save and restore memory
      PLUS_SAVER7 .BLKW #1
      PLUS_SAVER1 .BLKW #1
      PLUS_SAVER2 .BLKW #1
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;input R3, R4
;out R0
MIN   
;your code goes here
      ST R7,MIN_SAVER7        ;Stores R7
      ST R1, MIN_SAVER1       ;stores R1
      ST R2, MIN_SAVER2       ;save popped value of R3
      AND R5,R5, #0     ;clear R5
      JSR POP     ;load value into r0
      ADD R5,R5, #0     ; check overflow
      BRp PRINT_INVALID_MESSAGE
      ADD R1,R0,#0      ;store R0 into r1
      NOT R1,R1         ;negate r1
      ADD R1,R1,#1
      JSR POP     ;store 2nd value into r0
      ADD R5,R5,#0      ;check overflow
      BRp PRINT_INVALID_MESSAGE
      ADD R2,R0,#0      ;store R0 into R2
      ADD R0,R1,R2      ;Add R1 and R2
      JSR PUSH

      LD R2, MIN_SAVER2       ;Resore regsier
      LD R1, MIN_SAVER1       ;restore register
      LD R7, MIN_SAVER7       ;restore register
      RET
      MIN_SAVER1 .BLKW #1
      MIN_SAVER2 .BLKW #1
      MIN_SAVER7 .BLKW #1
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;input R3, R4
;out R0
MUL   
;your code goes here
      ST R7,MUL_SAVER7        ;stores R7
      ST R1,MUL_SAVER1        ;stores R1
      ST R2,MUL_SAVER2        ;stores R2
      AND R5,R5,#0      ;clear R5
      JSR POP     ;Load into r0
      ADD R5,R5,#0      ;checks overflow
      BRp PRINT_INVALID_MESSAGE
      ADD R1,R0,#0      ;load R0 into R1
      BRn NEG     ; if neg jump to multiplying negs
      JSR POP     ; load 2nd value into r0
      ADD R5,R5,#0      ;check for overflow
      BRp PRINT_INVALID_MESSAGE
      ADD R2,R0,#0      ;and R0 into R2 to base
      AND R0,R0,#0      ; clear R0
MULT_LOOP
      ADD R0,R0,R2      ; add R2 and R0 to get multiplying effect
      ADD R1,R1,#-1     ; dcrease the counter which is the multiple
      BRp MULT_LOOP     
      JSR PUSH          ;push new answer into stack
      LD R2, MUL_SAVER2       ;Resore regsier
      LD R1, MUL_SAVER1       ;restore register
      LD R7, MUL_SAVER7
      RET
;Negative work as postive multiple loop but before you push you negate your final answer
NEG
JSR POP
ADD R5,R5,#0
BRp PRINT_INVALID_MESSAGE
ADD R2,R0,#0
AND R0,R0,#0
MULT_LOOP_TWO
ADD R0,R0,R2
      ADD R1,R1,#1
      BRp MULT_LOOP_TWO
      NOT R0,R0
      ADD R0,R0,#1
      JSR PUSH
      LD R2, MUL_SAVER2       ;Resore regsier
      LD R1, MUL_SAVER1       ;restore register
      LD R7, MUL_SAVER7       ;restore register
RET
MUL_SAVER1 .BLKW #1
MUL_SAVER2 .BLKW #1
MUL_SAVER7 .BLKW #1

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;input R3, R4
;out R0
DIV   
;your code goes here

AND R0,R0,#0
ST R7, DIV_SAVER7       ;store register
ST R1, DIV_SAVER1       ;store register
ST R2,DIV_SAVER2        ;store register
AND R5,R5,#0      ;clear regsiter
JSR POP     ;load value into R0
ADD R5,R5,#0      ;checks for overflow
BRp PRINT_INVALID_MESSAGE
ADD R1,R0,#0      ; loads R0 into R1
JSR POP     ; load the numerator  into R0
ADD R5,R5,#0      ; check overflow
BRp PRINT_INVALID_MESSAGE     
ADD R2,R0,#0      ;loads R0 into R2
BRn PRINT_INVALID_MESSAGE
AND R0,R0,#0      ;clear R0

NOT R1,R1         ;negate divider
ADD R1,R1,#1      
; subrtracts until it proudce a negative number
;and add 1 to each loop itertion to show how many times it fits into that numerator.
DIV_LOOP
ADD R2,R2,R1
BRn DIV_DONE
ADD R0,R0,#1
BRnzp DIV_LOOP
DIV_DONE
JSR PUSH    ;Load result into stack
LD R7, DIV_SAVER7 ;restore register
LD R1,DIV_SAVER1  ;restore register
LD R2, DIV_SAVER2 ;restore register
RET

DIV_SAVER1 .BLKW #1
DIV_SAVER2 .BLKW #1
DIV_SAVER7 .BLKW #1     
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;input R3, R4
;out R0
EXP   ;works similar to multiply
;your code goes here
      ST R7,EXP_SAVER7
      ST R1,EXP_SAVER1
      ST R2,EXP_SAVER2
      JSR POP
      ADD R5,R5,#0
      BRp PRINT_INVALID_MESSAGE
      ADD R1,R0,#0
      JSR POP
      ADD R5,R5,#0
      BRp PRINT_INVALID_MESSAGE
      ADD R2,R0,#0
      BRn PRINT_INVALID_MESSAGE
      ST R2,SAVE_R2
      ADD R6,R1,#0;checks if power of zero
      BRz POWER_OF_ZERO       
      ADD R6,R1,#-1           ;checks if power of zero
      BRz POWER_OF_ONE  
      ADD R1,R1,#-2           ;if not either decrease the loop by 2 ex 3^4 is just 3*3*3*3 which can simiplied to 9*3*3 so you only need 2 loops
      ;works like the mult subroutine except has an outer counter that repeats mult loop
      EXP_LOOP ;
      AND R0,R0,#0
      ST R1, EXPONENT
      LD R1,SAVE_R2
      EXPMULT_LOOP
      ADD R0,R0,R2
      ADD R1,R1,#-1
      BRp EXPMULT_LOOP
      AND R2,R2,#0
      ADD R2,R2,R0
      LD R1,EXPONENT
      ADD R1,R1,#-1
      BRzp EXP_LOOP
      JSR PUSH
      LD R1,EXPONENT
      LD R1,EXP_SAVER1
      LD R2,EXP_SAVER2
      LD R7,EXP_SAVER7
      RET
      ;used for the power of one special case in R0
POWER_OF_ONE
ADD R0,R2,#0
JSR PUSH
LD R1,EXP_SAVER1
LD R2,EXP_SAVER2
LD R7,EXP_SAVER7

RET
;Used to produce power of zero special cases
POWER_OF_ZERO
AND R0,R0,#0
ADD R0,R0,#1
JSR PUSH
LD R1,EXP_SAVER1
LD R2,EXP_SAVER2
LD R7, EXP_SAVER7
RET
EXPONENT .BLKW #1
SAVE_R2 .BLKW #1
;IN:R0, OUT:R5 (0-success, 1-fail/overflow)
;R3: STACK_END R4: STACK_TOP
;
PUSH  
      ST R3, PUSH_SaveR3      ;save R3
      ST R4, PUSH_SaveR4      ;save R4
      AND R5, R5, #0          ;
      LD R3, STACK_END  ;
      LD R4, STACk_TOP  ;
      ADD R3, R3, #-1         ;
      NOT R3, R3        ;
      ADD R3, R3, #1          ;
      ADD R3, R3, R4          ;
      BRz OVERFLOW ;stack is full
      STR R0, R4, #0          ;no overflow, store value in the stack
      ADD R4, R4, #-1         ;move top of the stack
      ST R4, STACK_TOP  ;store top of stack pointer
      BRnzp DONE_PUSH         ;
OVERFLOW
      ADD R5, R5, #1          ;
DONE_PUSH
      LD R3, PUSH_SaveR3      ;
      LD R4, PUSH_SaveR4      ;
      RET
PUSH_SaveR3 .BLKW #1    ;
PUSH_SaveR4 .BLKW #1    ;
;OUT: R0, OUT R5 (0-success, 1-fail/underflow)
;R3 STACK_START R4 STACK_TOP
POP   
      ST R3, POP_SaveR3 ;save R3
      ST R4, POP_SaveR4 ;save R3
      AND R5, R5, #0          ;clear R5
      LD R3, STACK_START      ;
      LD R4, STACK_TOP  ;
      NOT R3, R3        ;
      ADD R3, R3, #1          ;
      ADD R3, R3, R4          ;
      BRz UNDERFLOW           ;
      ADD R4, R4, #1          ;
      LDR R0, R4, #0          ;
      ST R4, STACK_TOP  ;
      BRnzp DONE_POP          ;
UNDERFLOW
      ADD R5, R5, #1          ;
DONE_POP
      LD R3, POP_SaveR3 ;
      LD R4, POP_SaveR4 ;
      RET
POP_SaveR3  .BLKW #1    ;
POP_SaveR4  .BLKW #1    ;
STACK_END   .FILL x3FF0 ;
STACK_START .FILL x4000 ;
STACK_TOP   .FILL x4000 ;




;labels used to make checking operends easier and saving register easier

EQUAL_SIGN .FILL #61


PRINT_SaveR4  .BLKW #1;
PRINT_SaveR3  .BLKW #1;
INVALID_M .STRINGZ "Invalid Expression"
EXP_SAVER1 .BLKW #1
EXP_SAVER2 .BLKW #1
EXP_SAVER7 .BLKW #1
EXP_EXPONENT .BLKW #1


.END
