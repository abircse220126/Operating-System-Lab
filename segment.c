#include <stdio.h>
#include <stdlib.h>

// global variable
int global_var;

void check_segment(int *ptr) {
    int local_var;
    int *heap_var = (int *)malloc(sizeof(int));

    printf("\nAddress of Global Variable : %p", &global_var);
    printf("\nAddress of Local Variable (Stack) : %p", &local_var);
    printf("\nAddress of Heap Variable : %p", heap_var);
    printf("\nAddress of Given Variable : %p", ptr);

    if (ptr >= &local_var && ptr <= (&local_var + 1000)) {
        printf("\nGiven variable is in STACK segment\n");
    }
    else if (ptr >= heap_var && ptr <= (heap_var + 1000)) {
        printf("\nGiven variable is in HEAP segment\n");
    }
    else {
        printf("\nGiven variable is in GLOBAL segment\n");
    }

    free(heap_var);
}

int main() {
    int stack_var;
    int *heap_var = (int *)malloc(sizeof(int));

    printf("Checking STACK variable:");
    check_segment(&stack_var);

    printf("\nChecking HEAP variable:");
    check_segment(heap_var);

    printf("\nChecking GLOBAL variable:");
    check_segment(&global_var);

    free(heap_var);
    return 0;
}