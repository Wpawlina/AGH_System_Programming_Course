#include <stdlib.h>
#include <sys/types.h>
#include <sys/signal.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>

volatile int count=0;

void handle_ctrl_c()
{
    printf("\n Pressed Ctrl + C \n");
}


void inform(int sender_pid,int new_mode)
{
    union sigval value;
    value.sival_int = new_mode;
    sigqueue(sender_pid, SIGUSR1, value);

}

void handle(int sig, siginfo_t *info, void *context)
{
    int new_mode = info->si_int;
    int sender_pid = info->si_pid;
    if(new_mode<1 || new_mode>5)
    {
        printf("Bad arguments \n");
        return;
    }

    switch (new_mode)
    {
        case 1:
            printf("Received signals: %d\n", ++count);
            signal(SIGINT,SIG_DFL);
            inform(sender_pid,new_mode);
            
            break;
        case 2:
            signal(SIGINT,SIG_DFL);
            int i=0;
            sigset_t waiting;
            sigemptyset(&waiting);
            inform(sender_pid,new_mode);
            
            while(1==1)
            {
                printf("%d\n", ++i);
                sleep(1);
                sigpending(&waiting);
                if(sigismember(&waiting, SIGUSR1))
                {
                    break;
                }
                
            }
            break;
        case 3:
            signal(SIGINT,SIG_IGN);
            inform(sender_pid,new_mode);
            break;
        case 4:
            signal(SIGINT, handle_ctrl_c);
            inform(sender_pid,new_mode);
            break;
        case 5:
            printf("Finishing process\n");
            inform(sender_pid,new_mode);
            exit(0);
            break;
    }
}

int main()
{
    printf("Catcher PID: %d\n", getpid());
    struct sigaction sa;
    sa.sa_sigaction = handle;
    sa.sa_flags = SA_SIGINFO;
    
    sigset_t waiting;
    sigemptyset(&waiting);
    sigfillset(&waiting);
    sigdelset(&waiting, SIGINT);
    sigdelset(&waiting, SIGUSR1);
    sigaction(SIGUSR1, &sa, NULL);

    while(1==1)
    {   
        sigsuspend(&waiting);
    }
}

