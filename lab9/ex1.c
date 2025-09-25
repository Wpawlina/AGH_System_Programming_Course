#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <math.h>
#include <sys/time.h>


struct thread_arg
{
    long double a;
    long double b;
    long double d;
};
   


long double parselongdouble(const char *str) {
    char *endptr;
    long double value = strtof(str, &endptr);

    if (endptr == str) {
        printf("Błąd: nie można sparsować liczby zmiennoprzecinkowej.\n");
        exit(1);
    }

    return value;
}

long double f(long double x)
{
    return 4.0 / (1.0 + x * x);
}

long double calculateIntegral(long double f(long double), long double a, long double b,long double h)
{
    long double sum=0.0;
    int n = (int)ceil((b-a)/ h);
    for (int i = 0; i < n; i++)
    {
        long double x = a + (i * h) + 0.5 * h;
        sum +=h*f(x);
    }
    return sum;

}


void* worker(void* arg)
{
    struct thread_arg *args =(struct thread_arg*)arg;
    long double a = args->a;
    long double b = args->b;
    long double d = args->d;
    
    long double *result = malloc(sizeof(long double));
    *result = calculateIntegral(f, a, b, d);
    pthread_exit(result);
    
}
    




int main(int argc, char* argv[])
{

    if(argc<3)
    {
        printf("Bad arguments ");
        exit(1);
    }

    long double d=parselongdouble(argv[1]);
    int k=atoi(argv[2]);
    struct thread_arg  **args = malloc(k * sizeof(struct thread_arg));
    pthread_t *threads=malloc(k * sizeof(pthread_t));
    void** result = malloc(k * sizeof(void*));

    long double h=(long double)1/(long double)k;

    struct timeval start, end;    
    gettimeofday(&start, NULL);

    for(int i=0;i<k;i++){
        args[i] = malloc(sizeof(struct thread_arg));
        args[i]->a=i*h;
        args[i]->b=args[i]->a+h;
        args[i]->d=d;
        pthread_create(&threads[i], NULL, worker, args[i]);
        
    }

    long double sum=0.0;
    for(int i=0;i<k;i++){
        pthread_join(threads[i], &result[i]);
        sum+=*(long double*)result[i];;
        free(args[i]);
        free(result[i]);

    }
    printf("Sum: %.10Lf\n", sum);
    gettimeofday(&end, NULL);
    long double elapsed_time = (end.tv_sec - start.tv_sec) + ((end.tv_usec - start.tv_usec) / 1000000.0);    
    printf("Czas wykonania dla k=%d: %.10Lf sekund\n", k, elapsed_time);

    free(args);
    free(threads);
    free(result);

    return 0;


}