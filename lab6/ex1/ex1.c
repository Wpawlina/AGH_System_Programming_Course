#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <math.h>
#include <sys/time.h>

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

double calculateConcurrently(double f(double), int k ,double d)
{
    double sum=0.0;
    double h = 1.0 / (double)k;
    int rd[k];
    for (int i=0;i<k;i++)
    {
        double a =i * h;
        double b = a + h;
        int fd[2];
        if (pipe(fd) == -1) {
            perror("pipe");
            exit(EXIT_FAILURE);
        }
        
        pid_t pid=fork();
        if(pid<0)
        {
            printf("Fork failed \n");
            return 1;
        }
        else if(pid==0)
        {
            close(fd[0]);
            double result = calculateIntegral(f, a, b,d);
            write(fd[1], &result, sizeof(result));
            close(fd[1]);
            exit(0);

        }
        else
        {
            rd[i]=fd[0];
            close(fd[1]);
        }

    }
    for (int i=0;i<k;i++)
    {
        double result;
        read(rd[i], &result, sizeof(result));
        sum += result;
        close(rd[i]);
    }


   
    return sum;
}




int main(int argc, char* argv[])
{
    if(argc<3)
    {
        printf("Bad arguments ");
        exit(1);
    }

    float d=parseFloat(argv[1]);
    int n=atoi(argv[2]);

    double mint=0.0;
    double maxt=1.0;
    int mini=0;
    int maxi=0;


    
    for(int i=1;i<=n;i++)
    {
        struct timeval start, end;
        
        gettimeofday(&start, NULL);
        double result = calculateConcurrently(f, i,d);
        gettimeofday(&end, NULL);
        double elapsed_time = (end.tv_sec - start.tv_sec) + 
        ((end.tv_usec - start.tv_usec) / 1000000.0);
        
        printf("Czas wykonania dla n=%d: %.10f sekund\n", i, elapsed_time);
        printf("Wynik dla n=%d: %.10f\n", i, result);
        if(i==1)
        {
            mint=elapsed_time;
            maxt=elapsed_time;
          
            mini=i;
            maxi=i;
        }
        else
        {
            if(elapsed_time<mint)
            {
                mint=elapsed_time;
                mini=i;
            }
            if(elapsed_time>maxt)
            {
                maxt=elapsed_time;
                maxi=i;
            }

        }

    }
    printf("Minimalny czas wykonania: %.10f sekund dla n=%d\n", mint, mini);
    printf("Maksymalny czas wykonania: %.10f sekund dla n=%d\n", maxt, maxi);





}