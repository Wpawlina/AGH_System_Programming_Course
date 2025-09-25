#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int global = 0;


int main(int argc,char *argv[])
{
    int status;
    if(argc<2)
    {
        printf("Bad arguments \n");
        return 1;
    }
    printf("Main program %s \n",argv[0]);
    int local=0;
    pid_t spid = fork();
    if(spid<0)
    {
        printf("Fork failed \n");
        return 1;
    }
    else  if(spid==0)
    {
        printf("Child process \n");
        printf("child pid = %d parent pid = %d \n",getpid(),getppid());
        printf("child's local = %d child global = %d \n",local,global);
        int result=execl("/bin/ls","ls",argv[1],NULL);
        printf("execl status = %d \n",result);
        local++;
        global++;
       
    }
    else
    {
        wait(&status);
        printf("Parent process \n");
        printf("parent pid = %d child pid = %d \n",getpid(),spid);
        printf("parent's local = %d parent global = %d \n",local,global);
        printf("Child process exited with status = %d \n",status);  
        sleep(1);  
        exit(status);
    }
    
    return 0; 
}