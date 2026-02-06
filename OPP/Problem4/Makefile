CC      = mpicc
CFLAGS  = -O3 -std=c11 -Wall -Wextra

all: lab4

lab4: lab4.c
	$(CC) $(CFLAGS) -o $@ $<

run: lab4
	mpirun -np 4 ./lab4 200 200  > output.txt

clean:
	rm -f lab4 output.txt
