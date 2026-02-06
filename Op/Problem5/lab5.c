#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int global_var = 10;  

int main(void) {
    int local_var = 20;  

    printf("Before fork:\n");
    printf("  global_var %p = %d\n", &global_var, global_var);
    printf("  local_var  %p = %d\n", &local_var,  local_var);
    printf("  PID = %d\n\n", getpid());

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
  
        printf("[Child] PID = %d, PPID = %d\n", getpid(), getppid());

        printf("[Child] global_var  %p = %d\n", &global_var, global_var);
        printf("[Child] local_var  %p = %d\n", &local_var,  local_var);

        global_var = 30;
        local_var  = 40;
        printf("[Child] modified global_var = %d\n", global_var);
        printf("[Child] modified local_var  = %d\n", local_var);
        sleep(1000);
        exit(5);
    }
    else {

        printf("[Parent] after fork, before sleep:\n");
        printf("  global_var  %p = %d\n", &global_var, global_var);
        printf("  local_var  %p = %d\n\n", &local_var,  local_var);

        // sleep(30);

        int status;
        pid_t w = waitpid(pid, &status, 0);
        if (w == -1) {
            perror("waitpid");
            exit(EXIT_FAILURE);
        }

        if (WIFEXITED(status)) {
            printf("[Parent] Child exited normally, code = %d\n", WEXITSTATUS(status));
        }
        else if (WIFSIGNALED(status)) {
            printf("[Parent] Child killed by signal %d\n", WTERMSIG(status));
        }
        else {
            printf("[Parent] Child ended for unknown reason\n");
        }

        return 0;
    }
}
