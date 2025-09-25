#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>



int main(int argc,char *argv[])
{
    if(argc<2)
    {
        printf("Bad arguments \n");
        return 1;
    }

    printf("Main program pid=%d ppid=%d \n",getpid(),getppid());

    int n=atoi(argv[1]);
    pid_t spid = 0;
    for( int i=0;i<n;i++)
    {
       
        spid=fork(); 
        if(spid==0)
        {
            pid_t pid =getpid();
            pid_t ppid =getppid();
            printf("pid=%d ppid=%d \n",pid,ppid);
            break;
        }
     
    }


   
    
    if(spid!=0)
    {
        while(wait(NULL)>0);
        printf("Forked processes %d \n",n);
    }
    
    return 0;
    
   
}