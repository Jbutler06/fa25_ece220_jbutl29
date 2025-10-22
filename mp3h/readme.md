### ECE 220 Honors Section
# MP3 - Parallel Mergesort

In MP3H, you will write a merge sort algorithm on a linked list with ~1,000,000 nodes. You will implement both a serial and parallel version, and then compare their sorting speeds. **This MP has many parts to it, so it is strongly encouraged to start early.**

### General Guidelines
1. **Read all files before you start!** Some functions have already been provided to you. There are also useful functions for debugging available as well.
2. You can vary the number of threads spawned in `merge_sort_parallel.c` by changing `THRESHOLD` parameter.
3. Do not touch any of the python files.

---
### Usage:  
    
  1. Generate 1,048,576 random integer [0, 1048576) data in the input file, one number per line

    $ python3 generate_data.py

  2. Compile programs

    $ make all

  3. Run both versions of mergesort

    $ ./merge_sort_serial
    $ ./merge_sort_parallel
  The sorted linked list will be saved in `serial_output.txt` and `parallel_output.txt` respectively.

  4. Compare the output and speedup of both versions of mergesort

    $ python3 benchmark.py

--- 
### Programming Tasks:
  1. Complete list utility functions in **`ll.c`**: `make_node`, `insert_at_head`, `get_ll_length`, `free_list`.  
  2. Complete merge sort helper functions in **`merge_sort.c`**: `split_ll`, `merge_ordered_ll`, and `merge_sort`.  
  3. Complete the sequential version main function in **`merge_sort_serial.c`**
  4. Complete the recursive thread wrapper and main function (root thread) in **`merge_sort_parallel.c`**

### Debugging
Because there are many parts to this MP, we have provided some simple tests for your merge sort functionality. **These tests are not conclusive and you are allowed to modify the code to help debug as you see fit.** Run the following to test:
```bash
$ make merge_sort_test
$ ./merge_sort_test 0
$ ./merge_sort_test 1
$ ./merge_sort_test 2
```
To further debug, make use of gdb to step through line by line. For example:
```bash
$ gdb --args ./merge_sort_test 0
```
You are also allowed to change the input files for each test by passing in additional parameters:
```bash
$ ./merge_sort_test 0 test.txt               (requires 1 file)
$ ./merge_sort_test 1 testa.txt testb.txt    (requires 2 files)
$ ./merge_sort_test 2 test.txt               (requires 1 file)
```
where ```test.txt```, ```testa.txt```, ```testb.txt``` are created by the student. If no files are provided, the test will default to the files in the folder ```test_files/```.

---
### Report:
In your report, you should address the following questions:
1. What is the speedup that you get from `benchmark.py` when using `THRESHOLD = 1024`? Is it slower or faster than the sequential `merge_sort`? Why?

2. Try changing the threshold to 1. What happens when you run `./merge_sort_parallel`? Why? (Hint: try running the program with valgrind. What is the size of `pthread_t` structure? How many `pthread_t` objects did your program allocate with `THRESHOLD = 1`?)

3. As you increase the threshold, what happens to the total number of threads? Try tuning the threshold until you get a reasonable speedup (`>= 1.33X`). Include the parameter and the benchmark result in your report.

4. Modify the `THRESHOLD` and observe the runtime. Sketch a graph with x-axis as `THRESHOLD` and y-axis as `RUNTIME` and explain the graph's shape.

5. Draw out the recursive tree of what would happen if you called the `merge_sort` function on the following linked list.
    
  <p align="center">
    <img src="./images/LinkedListMp3h.png?raw=true" alt="question5image" />
  </p>

---
##### End MP3H