#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int a = 10, b = 5;
    int fd[2];   // this is for piping . that is a communication channel between child and parent
    pid_t pid;
    int result;

    // create a process for addition operation
    pipe(fd);  //creating a pipe
    pid = fork();

    if (pid == 0) {
        close(fd[0]); // read is close because child will do only write operation
        result = a + b;
        write(fd[1], &result, sizeof(result));
        close(fd[1]);
    } else {
        wait(NULL);
        close(fd[1]); // write close
        read(fd[0], &result, sizeof(result));
        printf("Parent: Addition = %d\n", result);
        close(fd[0]);
    }

    // Subtraction
    pipe(fd);
    pid = fork();

    if (pid == 0) {
        close(fd[0]);
        result = a - b;
        write(fd[1], &result, sizeof(result));
        close(fd[1]);
    } else {
        wait(NULL);
        close(fd[1]);
        read(fd[0], &result, sizeof(result));
        printf("Parent: Subtraction = %d\n", result);
        close(fd[0]);
    }

    // Multiplication
    pipe(fd);
    pid = fork();

    if (pid == 0) {
        close(fd[0]);
        result = a * b;
        write(fd[1], &result, sizeof(result));
        close(fd[1]);
    } else {
        wait(NULL);
        close(fd[1]);
        read(fd[0], &result, sizeof(result));
        printf("Parent: Multiplication = %d\n", result);
        close(fd[0]);
    }

    // Division
    pipe(fd);
    pid = fork();

    if (pid == 0) {
        close(fd[0]);
        result = a / b;
        write(fd[1], &result, sizeof(result));
        close(fd[1]);
    } else {
        wait(NULL);
        close(fd[1]);
        read(fd[0], &result, sizeof(result));
        printf("Parent: Division = %d\n", result);
        close(fd[0]);
    }

    return 0;
}