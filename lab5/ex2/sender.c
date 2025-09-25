#include <stdlib.h>
#include <sys/types.h>
#include <sys/signal.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>


void handle_receive()
{
    printf("Signal received \n");
    exit(0);
}


int main(int argc, char *argv[])
{
    if(argc < 3)
    {
        printf("Bad arguments \n");
        return 1;
    }

    int catcher_pid = atoi(argv[1]);
    int new_mode = atoi(argv[2]);
    if(new_mode<1 || new_mode>5)
    {
        printf("Bad arguments \n");
        return 1;
    }
    union sigval value;
    value.sival_int = new_mode;
    sigqueue(catcher_pid, SIGUSR1, value);

    signal(SIGUSR1, handle_receive);

    sigset_t waiting;
    sigemptyset(&waiting);
    sigfillset(&waiting);
    sigdelset(&waiting, SIGUSR1);
    sigdelset(&waiting, SIGINT);

    sigsuspend(&waiting);



    return 0;
}