CC=gcc
CFLAGS=-g -std=c99 -Wall -Werror -lpthread

all: acc_serial acc_parallel

.PHONY: acc_serial
acc_serial: acc_serial.o
	$(CC) $(CFLAGS) acc_serial.o -o acc_serial

.PHONY: acc_parallel
acc_parallel: acc_parallel.o
	$(CC) $(CFLAGS) acc_parallel.o -o acc_parallel

.PHONY: acc_serial.o
acc_serial.o:
	$(CC) $(CFLAGS) -c acc_serial.c

.PHONY: acc_parallel.o
acc_parallel.o:
	$(CC) $(CFLAGS) -c acc_parallel.c

clean:
	rm -f acc_serial.o acc_parallel.o acc_serial acc_parallel
	rm -f parallel_output.txt serial_output.txt
	rm -rf input
