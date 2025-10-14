# Compiler and flags
CC = gcc
CFLAGS = -g

# Targets
all: acc_serial acc_parallel

# Compile acc_serial
.PHONY: acc_serial
acc_serial: acc_serial.c
	$(CC) $(CFLAGS) -o acc_serial acc_serial.c

# Compile acc_parallel with pthread
.PHONY: acc_parallel
acc_parallel: acc_parallel.c
	$(CC) $(CFLAGS) -lpthread -o acc_parallel acc_parallel.c

# Clean up compiled files
clean:
	rm -f acc_serial acc_parallel
	rm -rf input

