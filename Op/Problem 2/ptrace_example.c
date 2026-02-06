#include <sys/ptrace.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

int main(void) {
    pid_t child = fork();
    if (child == -1) {
        perror("fork");
        return 1;
    }

    if (child == 0) {
        // Дочерний процесс
        if (ptrace(PTRACE_TRACEME, 0, NULL, NULL) == -1) {
            perror("ptrace");
            exit(1);
        }
        // Остановиться, чтобы родитель успел "подключиться" к трассировке
        kill(getpid(), SIGSTOP);

        // Здесь можно вызывать что угодно, например:
        write(1, "Child says hi!\n", 15);
        _exit(0);
    } else {
        // Родитель
        int status;
        waitpid(child, &status, 0);

        while (1) {
            // Разрешаем выполнение до следующего syscalls
            if (ptrace(PTRACE_SYSCALL, child, NULL, NULL) == -1) {
                perror("ptrace");
                break;
            }
            if (waitpid(child, &status, 0) == -1) {
                perror("waitpid");
                break;
            }
            if (WIFEXITED(status) || WIFSIGNALED(status)) {
                break;
            }

            // Здесь вход в syscall
            // Можно посмотреть номер вызова через ptrace(PTRACE_PEEKUSER, ...)

            // Разрешаем пройти syscall
            if (ptrace(PTRACE_SYSCALL, child, NULL, NULL) == -1) {
                perror("ptrace");
                break;
            }
            if (waitpid(child, &status, 0) == -1) {
                perror("waitpid");
                break;
            }
            if (WIFEXITED(status) || WIFSIGNALED(status)) {
                break;
            }

            // Здесь выход из syscall
        }

        printf("Child exited. Parent is done.\n");
    }

    return 0;
}
