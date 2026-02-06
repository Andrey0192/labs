#include <sys/syscall.h> // SYS_write
#include <unistd.h>      // syscall()
#include <stdio.h>

int main(void) {
    const char msg[] = "syscall!!!!!!!!\n";
    long r = syscall(SYS_write, 1, msg, sizeof(msg) - 1);
    if (r < 0) {
        perror("syscall write");
    }
    return 0;
}
