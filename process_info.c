#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid = fork();

    if (pid > 0) {
        printf("The parent process id is = %d\n", getpid());
        printf("The parent is terminating...\n");
    }
    else if (pid == 0) {
        sleep(3);
        printf("The child process id = %d\n", getpid());
        printf("The child process id after parent terminates = %d\n", getppid());
    }

    return 0;
}