#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

const int PATIENTS = 20;
const int MAX_DRUGS = 6;
const int PHARMACISTS = 3;
volatile int patients = 0;
volatile int drugs = 3;

volatile int patient_ids[3];

pthread_mutex_t patient_mutex=PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t drugs_mutex=PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t three_patients = PTHREAD_COND_INITIALIZER;
pthread_cond_t can_leave = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_empty = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_full = PTHREAD_COND_INITIALIZER;


const char* get_current_time()
{
    static char buffer[26];
    time_t t;
    struct tm *tm_info;

    time(&t);
    tm_info = localtime(&t);

    strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
    return buffer;
}

void* patient(void *arg)
{
    srand(time(NULL) ^ (pthread_self()<<16));
    int sleep_time = rand() % 4 + 2;
    int patient_id = *(int*)arg;
    const char* time = get_current_time();
    printf("[%s] - Pacjent(%d): ide do szpitale bede za %d s  \n", time, patient_id, sleep_time);
    sleep(sleep_time);
    pthread_mutex_lock(&patient_mutex);
    while(patients==3)
    {
        pthread_mutex_unlock(&patient_mutex);
        sleep_time = rand() % 4 + 2;
        printf("[%s] - Pacjent(%d): za dużo pacjentów, wracam pózniej  za %d s  \n", get_current_time(), patient_id,sleep_time);
        sleep(sleep_time);
        pthread_mutex_lock(&patient_mutex);
    }
    patients++;
    patient_ids[patients-1]=patient_id;
    if(patients==3)
    {
        printf("[%s] - Pacjent(%d): budzę lekarza \n", get_current_time(), patient_id);
        pthread_cond_broadcast(&three_patients);
    }
    while(patients<3)
    {
        printf("[%s] - Pacjent(%d): czeka %d pacjentow na lekarza  \n", get_current_time(), patient_id, patients);
        pthread_cond_wait(&three_patients, &patient_mutex);
    }
    pthread_cond_wait(&can_leave, &patient_mutex);
    pthread_mutex_unlock(&patient_mutex);
    printf("[%s] - Pacjent(%d): koncze wizyte  \n ", get_current_time(),patient_id);
    free(arg);

    return NULL;

}


void *pharmacist(void *arg)
{
    srand(time(NULL) ^ (pthread_self()<<16));
    int pharmacist_id=*(int*)arg;
    while(1)
    {
        int sleep_time = rand() % 11 + 5;
        printf("[%s] - Farmaceuta(%d): ide do szpitale bede za %d s  \n", get_current_time(), pharmacist_id, sleep_time);
        sleep(sleep_time);
        pthread_mutex_lock(&drugs_mutex);
        while(drugs==MAX_DRUGS)
        {
            printf("[%s] - Farmaceuta(%d): czakam na oproznienie apteczyki  \n", get_current_time(), pharmacist_id);
            pthread_cond_wait(&not_full, &drugs_mutex);
        }
        drugs=MAX_DRUGS;
        printf("[%s] - Farmaceuta(%d): dostarczam leki  \n", get_current_time(), pharmacist_id);
        pthread_cond_signal(&not_empty);
        printf("[%s] - Farmaceuta(%d): budze lekarza  \n", get_current_time(), pharmacist_id);
        pthread_mutex_unlock(&drugs_mutex);
        printf("[%s] - Farmaceuta(%d): zakonczylem dostawe  \n", get_current_time(), pharmacist_id);

    }
  
  

    return NULL;
}

void *doctor(void *arg)
{
    srand(time(NULL) ^ (pthread_self()<<16));
    while(1)
    {
        pthread_mutex_lock(&drugs_mutex);
        while(drugs<3)
        {
            printf("[%s] - Lekarz: czekam na leki  \n", get_current_time());
            pthread_cond_wait(&not_empty, &drugs_mutex);
        }

        pthread_mutex_lock(&patient_mutex);
        if(patients==3)
        {
            printf("[%s] - Lekarz: budze sie  \n", get_current_time());
            printf("[%s] - Lekarz: przyjmuje pacjentow  %d %d %d  \n", get_current_time(), patient_ids[0], patient_ids[1], patient_ids[2]);
            int time_sleep =rand() % 3 + 2;
            sleep(time_sleep);
            drugs-=3;
            patients=0;
            pthread_cond_broadcast(&can_leave);
            pthread_cond_signal(&not_full);
            pthread_mutex_unlock(&patient_mutex);
            pthread_mutex_unlock(&drugs_mutex);  
            printf("[%s] - Lekarz: zasypiam  \n", get_current_time());      
        }
        else
        {
            pthread_mutex_unlock(&patient_mutex);
            pthread_mutex_unlock(&drugs_mutex);
        }
        
       
           
    }
    return NULL;

   
}

int main(){

    pthread_t doctor_thread;
    pthread_t pharmacist_thread[PHARMACISTS];
    pthread_t patient_thread[PATIENTS];
    pthread_create(&doctor_thread, NULL, doctor, NULL);
    for(int i=0; i<PHARMACISTS; i++)
    {
        int *arg = malloc(sizeof(void*));
        *arg = i;
        pthread_create(&pharmacist_thread[i], NULL, pharmacist, arg);

    }

    for(int i=0; i<PATIENTS; i++)
    {
        int *arg = malloc(sizeof(void*));
        *arg = i;


        pthread_create(&patient_thread[i], NULL, patient, arg);
        
    }

    pthread_join(doctor_thread, NULL);
    for(int i=0; i<PHARMACISTS; i++)
    {
        pthread_join(pharmacist_thread[i], NULL);
    }
    for(int i=0; i<PATIENTS; i++)
    {
        pthread_join(patient_thread[i], NULL);
    }
    pthread_mutex_destroy(&patient_mutex);
    pthread_mutex_destroy(&drugs_mutex);
    pthread_cond_destroy(&three_patients);
    pthread_cond_destroy(&can_leave);
    pthread_cond_destroy(&not_empty);
    pthread_cond_destroy(&not_full);


    return 0;
}