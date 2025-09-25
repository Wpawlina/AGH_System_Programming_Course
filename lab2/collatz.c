#include <stdio.h>
#include "collatz.h"


int collatz_conjecture(int n)
{
    if (n%2==0)
        return n/2;
    return 3*n+1;
}


int test_collatz_conjecture(int input, int max_iter, int *steps)
{
    int next=input;
    for(int i=0;i<max_iter;i++)
    {
        next=collatz_conjecture(next);
        steps[i]=next;
        if (next==1)
            return i+1;
    }
    return 0;

}


