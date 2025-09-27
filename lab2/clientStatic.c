#include <stdio.h>
#include <stdlib.h>
#include "collatz.h"


int main(int argc, char *argv[]) {
    int n=7;
    int *steps=malloc(100*sizeof(int));
    int max_iter=100;
    int steps_taken=test_collatz_conjecture(n,max_iter,steps);
    if (steps_taken)
    {
        printf("Collatz conjecture converges to 1 for %d, steps taken: %d\n",n,steps_taken);
        for(int i=0;i<steps_taken;i++)
            printf("%d ",steps[i]);
        printf("\n");
    }
    else
        printf("Collatz conjecture does not converge to 1 in %d steps for %d\n",max_iter,n);


    n=34;
    max_iter=20;

    steps_taken=test_collatz_conjecture(n,max_iter,steps);
    if (steps_taken)
    {
        printf("Collatz conjecture holds for %d, steps taken: %d\n",n,steps_taken);
        for(int i=0;i<steps_taken;i++)
            printf("%d ",steps[i]);
        printf("\n");
    }
    else
        printf("Collatz conjecture does not converge to 1 in %d steps for %d\n",max_iter,n);


    n=27;
    max_iter=12;
    steps_taken=test_collatz_conjecture(n,max_iter,steps);
    if (steps_taken)
    {
        printf("Collatz conjecture holds for %d, steps taken: %d\n",n,steps_taken);
        for(int i=0;i<steps_taken;i++)
            printf("%d ",steps[i]);
        printf("\n");
    }
    else
        printf("Collatz conjecture does not converge to 1 in %d steps for %d\n",max_iter,n);

    free(steps);
    return 0;
}