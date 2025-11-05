### ECE 220 Honors Section
# MP4 - Cooperative Multitasking in LC-3

In MP4H & MP5H, you will be introduced to concepts of multitasking to LC-3. In MP4H, you will get to implement context switching for a simple cooperative multitasking LC-3 program. 

The premise behind cooperative multitasking is that the user programs tell the operating system when to switch to another task. Task information for this MP will be stored in *task control blocks (TCB)* that are part of a circular linked list (see `os1.asm` for more information about the structure).

In this MP, you will implement two basic accumulator user programs that will each occupy two task blocks within the LC3 OS. `TASK0` will add 1 to the `TASK0_ACC` and `SHARED_ACC` labels. `TASK1` will add 1 to the `TASK1_ACC` and `SHARED_ACC` labels. Each task will then call `TRAP_YIELD`, which should save all necessary task information for the current task in its respective TCB, and then load all information from the upcoming task's TCB.

### General guideines:   
1. Do not modify any of the given code in `os1.asm` or `usr1.asm` outside of the functions you will implement. You are encouraged to read through and understand it though.
2. Do not modify the `lc3tools` folder or `lc3h.sh` script.

---
### Modified LC3 Simulator
In the release there is a modified LC3 sim that allows for interrupts. Follow the steps to download and use the modified LC3 sim. 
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
1. Complete the `TASK0_LOOP` and `TASK1_LOOP` functions in `usr1.asm`.
2. Complete the `TRAP_YIELD` function in `os1.asm`.
3. Verify that the accumulator values and register swapping occurs properly.

### Testing
  1. Compile all `.asm` files with the modified LC3 assembler (lc3has). 
```bash
$ lc3has usr1.asm 
$ lc3has os1.asm 
```
  2. Load the `usr1.obj` and `os1.obj` files into the modified LC3 simulator GUI. We recommend using the GUI, though we have provided the command line version as well.
GUI:
```bash
$ lc3hsim-tk
```
Command line:
```bash
$ lc3hsim
(lc3sim) file usr1.obj
(lc3sim) file os1.obj
(lc3sim) file usr1.sym
(lc3sim) file os1.sym
```
  3. After loading `os1.obj` and `usr1.obj` set **PC** to **0x0200** and **PSR** to **0x8000**. This starts execution in unprivileged mode.
Command line:
```bash
(lc3sim) register PC x200
(lc3sim) register PSR x8000
``` 
  4. If you run the program and see `TASK0_ACC`, `TASK1_ACC`, and `SHARED_ACC` incrementing with `TASK0_ACC` + `TASK1_ACC` = `SHARED_ACC`, your implementation is correct. Be sure to check your registers when context switching to ensure they are maintained properly as well. *You may need to step through the OS boot code to reach the user program execution.*


---
### Report:
In your report answer the following questions and submit on Gradescope:
  1. In your own words explain the difference between cooperative multitasking and preemptive multitasking? 
    
  2. Give another analogy, not related to the one presented in the lecture, to show the difference between concurrent tasks and parallel computation? 
      
  3. Of the two figures below, which system is running concurrently and which system is running in parallel?

  <p align="center">
    <img src="./images/Question4p1C.png" alt="question3image" />
  </p>

  4. What is a Task Control Block? What is stored in it and why do we need it?

  5. Give an example of when cooperative multitasking could be insecure. (*Hint: Suppose a malicious user inserted their own user program.*)

---
##### End MP4H