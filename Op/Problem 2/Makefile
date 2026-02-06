.PHONY: all task1 task2 task3 task4 task5 task6 clean

all: task1 task2 task3 task4 task5 

################################################################################
# Task 1
################################################################################
hello_printf: hello_printf.c
	@gcc -Wall -Wextra -Werror -o hello_printf hello_printf.c

task1: hello_printf
	@echo "----- Task 1: Запуск hello_printf (printf) -----"
	@./hello_printf

################################################################################
# Task 2
################################################################################
hello_write: hello_write.c
	@gcc -Wall -Wextra -Werror -o hello_write hello_write.c

task2: hello_write
	@echo "----- Task 2: Запуск hello_write (write syscall) -----"
	@./hello_write

################################################################################
# Task 3
################################################################################
hello_syscall: hello_syscall.c
	@gcc -Wall -Wextra -Werror -o hello_syscall hello_syscall.c

task3: hello_syscall
	@echo "----- Task 3: Запуск hello_syscall (syscall wrapper) -----"
	@./hello_syscall

################################################################################
# Task 4
################################################################################
hello_asm: hello_asm.c
	@gcc -Wall -Wextra -Werror -o hello_asm hello_asm.c

task4: hello_asm
	@echo "----- Task 4: Запуск hello_asm (inline assembly) -----"
	@./hello_asm

################################################################################
# Task 6
################################################################################
ptrace_example: ptrace_example.c
	@gcc -Wall -Wextra -Werror -o ptrace_example ptrace_example.c

task6: ptrace_example
	@echo "----- Task 5: Запуск ptrace_example (перехват системных вызовов) -----"
	@./ptrace_example

################################################################################
# Task 6
################################################################################
task5:
	@echo "----- Task 6: Запуск strace для kernel.org -----"
	@strace wget kernel.org

################################################################################
# Delete
################################################################################
clean:
	@rm -f hello_printf hello_write hello_syscall hello_asm ptrace_example index.html
	@echo "Очищено"

