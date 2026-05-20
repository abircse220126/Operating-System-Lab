#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

int main() {
    int pid = fork();
    int fd;
    char buffer[100];

    if (pid < 0) {
        return 1;
    }

    if (pid == 0) {
        fd = open("file.txt", O_WRONLY | O_CREAT, 0644);
        if (fd < 0) return 1;

        write(fd, "Hello from child process", 25);
        close(fd);
        printf("child done writing\n");
    }
    else {
        wait(NULL); // wait for child to finish

        fd = open("file.txt", O_RDONLY);
        if (fd < 0) return 1;

        read(fd, buffer, sizeof(buffer));
        close(fd);
        printf("parent read %s\n",buffer);
    }
    return 0;
}