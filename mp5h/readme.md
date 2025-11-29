### ECE 220 Honors Section
# MP5 - Preemptive Multitasking in LC-3

In MP4H & MP5H, you will be introduced to concepts of multitasking to LC-3. In MP5H, you will get to implement context switching for a simple preemptive multitasking LC-3 program.

The premise behind cooperative multitasking is that operating system decides when to switch to another task, typically using a timer with fixed time slots for each task. Task information for this MP will be stored in *task control blocks (TCB)* that are part of a circular linked list (see `os1.asm` for more information about the structure).

In this MP, simliarly to MP4H, you will implement two basic accumulator user programs that will each occupy two task blocks within the LC3 OS. `TASK0` will add 1 to the `TASK0_ACC` and `SHARED_ACC` labels. `TASK1` will add 1 to the `TASK1_ACC` and `SHARED_ACC` labels.

You must also implement `TMR_INT` and `CNTX_SWITCH`. `TMR_INT` represents an interrupt handler for the timer device. In our use case, the timer is based on a fixed number of instructions run. The timer interrupt handler, `TMR_INT`, is then called after the fixed number of instructions, which should perform a context switch if the executing task is in user mode. The `CNTX_SWITCH` function acts similarly to MP4H, however there will be subtle differences because interrupt handlers execute in supervisor mode. *Where do supervisor mode functions execute? How does this affect the registers?*

### General guideines:   
1. Do not modify any of the given code in `os2.asm` or `usr2.asm` outside of the functions you will implement. You are encouraged to read through and understand it though.
2. Do not modify the `lc3tools` folder or `lc3h.sh` script.

---
### Modified LC3 Simulator
In the release there is a modified LC3 sim that allows for interrupts. Follow the steps to download and use the modified LC3 sim. **If you already did this in MP4H, you don't need to do it again.**

  1. Download the lc3htools zip file and extract it
  2. Change directories into the lc3htools extracted folder
  3. Run the provided bash script to install lc3htools

    $ bash ./lc3h.sh
  
  You should see the following output:

    lc3htools made
    lc3has set.
    lc3hconvert set.
    lc3hsim set.
    lc3hsim-tk set.

  4. Source the changes

    $ source ~/.bashrc

  5. Test lc3h commands
  
  You should now be able to call `lc3has`,`lc3hsim`,`lc3hconvert`,`lc3hsim-tk` to compile and test your code as you would in lc3tools!

---
### Programming Tasks
1. Complete the `TASK0_LOOP` and `TASK1_LOOP` functions in `usr2.asm`.
2. Complete the `TMR_INT` and `CNTX_SWITCH` functions in `os2.asm` to complete the interrupt handler.
3. Verify that register swapping occurs properly.

### Testing:  
1. Compile all `.asm` files with the modified LC3 assembler (lc3has). 
```bash
$ lc3has usr2.asm 
$ lc3has os2.asm 
```

  2. Load the `usr2.obj` and `os2.obj` files into the modified LC3 simulator GUI. We recommend using the GUI, though we have provided the command line version as well.
GUI:
```bash
$ lc3hsim-tk
```
Command line:
```bash
$ lc3hsim
(lc3sim) file usr2.obj
(lc3sim) file os2.obj
(lc3sim) file usr2.sym
(lc3sim) file os2.sym
```

  3. After loading `os2.obj` and `usr2.obj` set **PC** to **0x0200** and **PSR** to **0x0000**. This starts execution in priviliged mode. **Note the difference from MP4H.**
Command line:
```bash
(lc3sim) register PC x200
(lc3sim) register PSR x0000
``` 

  4. If you run the program and see your registers properly saving and reloading when context switching, then your implementation is correct. The accumulator values should not be the same (*Why?*). *You may need to step through the OS boot code to reach the user program execution.*


---
### Report:
In your report, you should address the following questions:
  1. What is the difference between your `TASK0_LOOP` implementation in MP4H and MP5H? Why is there a difference? 
    
  2. Step through your preemptive context switching program. You should notice that `TASK0_ACC` + `TASK1_ACC` != `SHARED_ACC`, unlike what was seen in MP4H. What is the reason and is there a way to fix it? (*Hint: Think about MP2H*)
      
  3. There are 3 things that occur when setting `PSR` to `0x0000`. What are they?

  4. How do we restore the PC in MP4H vs MP5H? (Hint: what's the difference between the last line of `TRAP_YIELD` vs `CNTX_SWITCH`)

  5. What are the tradeoffs to cooperative vs. preemptive multitasking? Provide advantages and disadvantages for both.

---
##### End MP5H