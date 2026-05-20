#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int counter = 0;

int main() {
    int i;
    for(i = 0; i < 3; i++) {
        if(fork() == 0) {
            for(int j = 0; j < 5; j++) {
                int temp = counter;
                temp++;
                sleep(1); // delay
                counter = temp;
                printf("Process %d: Counter = %d\n", getpid(), counter);
            }
            return 0;
        }
    }
    for(i = 0; i < 3; i++) {
        wait(NULL);
    }
  return 0;
}
