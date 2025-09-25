#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>



float parseFloat(const char *str) {
    char *endptr;
    float value = strtof(str, &endptr);

    if (endptr == str) {
        printf("Błąd: nie można sparsować liczby zmiennoprzecinkowej.\n");
        exit(1);
    }

    return value;
}



int main(int argc, char* argv[])
{
    struct stat buf;
    if(argc<3)
    {
        printf("Bad arguments ");
        exit(1);
    }

  
    
    if(stat("calculate",&buf)==-1)
    {
        mkfifo("calculate",0666);
    }

    int fd=open("calculate",O_WRONLY);
    if(fd==-1)
    {
        perror("open");
        exit(1);
    }
    char *str=malloc(sizeof(argv[1])+sizeof(argv[2])+2);
    sprintf(str,"%s,%s",argv[1],argv[2]);
    write(fd,str,strlen(str));
    close(fd);
    free(str);
    if(stat("result",&buf)==-1)
    {
        mkfifo("result",0666);
    }


    fd=open("result",O_RDONLY);
    if(fd==-1)
    {
        perror("open");
        exit(1);
    }
    char *result=malloc(100);
    read(fd,result,100);
    close(fd);
    printf("Wynik: %s\n",result);
    
    return 0;


    

}

