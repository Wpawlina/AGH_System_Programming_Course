#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>
#include <signal.h>


void handle_signal(int sig)
{
    printf("Signal %d received \n", sig);
}


int main(int argc, char *argv[])
{
    if(argc < 2)
    {
        printf("Bad arguments \n");
        return 1;
    }

    if(strcmp(argv[1], "none") == 0)
    {
        signal(SIGUSR1, SIG_DFL);
        

    }
    else if(strcmp(argv[1],"ignore") ==0 )
    {
        printf("Ignoring signal \n");
        signal(SIGUSR1, SIG_IGN);
       
    }
    else if(strcmp(argv[1],"handle")==0)
    {

        signal(SIGUSR1, handle_signal);
        

    }
    else if(strcmp(argv[1],"mask")==0)
    {
        sigset_t set;
        sigemptyset(&set);
        sigaddset(&set, SIGUSR1);
        if(sigprocmask(SIG_BLOCK,&set, NULL)<0)
        {
            perror("sigprocmask error");
            exit(1);
        }
       
        
       
      
    

    }
    else
    {
        printf("Bad arguments \n");
        return 1;
    }

    raise(SIGUSR1);
    sigset_t waiting;
    sigemptyset(&waiting);

    int pending=sigpending(&waiting);
    if(pending<0)
    {
        perror("sigpending error");
        exit(1);
    }
    

    if(sigismember(&waiting, SIGUSR1)==1)
    {
        printf("Signal %d is blocked \n", SIGUSR1);
    }
    return 0;
}