.PHONY: all task1 task2 task3 clean


mpi1:
	@mpicc -o mpi1 mpi1.c -lm

task1: mpi1
	@echo ----------------запуск mpi1 с 15 процессами и N = 1000----------------
# 	@mpirun -np 10 ./mpi1 1000
	@mpirun --oversubscribe -np 4 ./mpi1 1000

clean:
	@rm -f ./mpi1