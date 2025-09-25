#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <math.h>

float parseFloat(const char *str) {
    char *endptr;
    float value = strtof(str, &endptr);

    if (endptr == str) {
        printf("Błąd: nie można sparsować liczby zmiennoprzecinkowej.\n");
        exit(1);
    }

    return value;
}

double f(double x)
{
    return 4.0 / (1.0 + x * x);
}


double calculateIntegral(double f(double), double a, double b,double h)
{
    double sum=0.0;
    int n = (int)ceil((b-a)/ h);
    for (int i = 0; i < n; i++)
    {
        double x = a + (i * h) + 0.5 * h;
        sum +=h*f(x);
    }
    return sum;

}


int main()
{
    struct stat buf;
    if(stat("calculate",&buf)==-1)
    {
        mkfifo("calculate",0666);
    }
    int fd=open("calculate",O_RDONLY);
    if(fd==-1)
    {
        perror("open");
        exit(1);
    }
    char *str=malloc(100);
    read(fd,str,100);
    close(fd);
    char *token = strtok(str, ",");
    char *arg1 = token;
    token = strtok(NULL, ",");
    char *arg2 = token;
    float a=parseFloat(arg1);
    float b=parseFloat(arg2);
    double result = calculateIntegral(f, a, b, 0.01);
    if(stat("result",&buf)==-1)
    {
        mkfifo("result",0666);
    }
    fd=open("result",O_WRONLY);
    if(fd==-1)
    {
        perror("open");
        exit(1);
    }
    char *result_str=malloc(100);
    sprintf(result_str, "%.10f", result);
    write(fd,result_str,strlen(result_str));
    close(fd);
    free(str);
    free(result_str);
    return 0;



}