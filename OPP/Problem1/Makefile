.PHONY: all task1 task2 task3 clean

N = 1000
threads = 8
all: test1 test2 test3 test4


matrix1 :
	@gcc -o matrix1 matrix1.c -lm
task1: matrix1
	@./matrix1



matrix2:
	@gcc -fopenmp matrix2.c -o matrix2 -lm
task2: matrix2 
	@./matrix2 $(N) $(threads)



matrix3 :
	@gcc  -fopenmp matrix3.c -o matrix3 -lm

task3: matrix3
	@./matrix3 $(N) $(threads)

matrix4 :
	@gcc  -fopenmp matrix4.c -o matrix4   -lm

task4: matrix4
	@./matrix4 $(N) $(threads)


clean:
	@rm -f matrix1 matrix2 matrix3 matrix4

test1: clean task1 clean

test2: clean task2 clean

test3: clean task3 clean

test4: clean task4 clean
