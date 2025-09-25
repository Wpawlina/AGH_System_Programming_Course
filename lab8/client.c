#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <semaphore.h>
#include <time.h>
#include <sys/wait.h>

#define CBUFF_SIZE 10
#define MSG_SIZE 11
#define QUEUE_NAME "/printer_queue"
#define SEM_NAME "/printer_client_sem"
#define CLIENTS 5

struct cbuff {
    char buffor[CBUFF_SIZE][MSG_SIZE];
    volatile int out;
    volatile int len;
};

int cbuff_push(const char* txt, struct cbuff *cbuff) {
    if (cbuff->len == CBUFF_SIZE)
        return -1;

    int position = (cbuff->out + cbuff->len) % CBUFF_SIZE;
    strncpy(cbuff->buffor[position], txt, MSG_SIZE);
    cbuff->len++;
    return 0;
}

void generate_random_message(char* msg,int client_id) {
    for (int i = 0; i < MSG_SIZE - 2; i++) {
        msg[i] = 'a' + rand() % 26;
    }
    msg[MSG_SIZE - 2] = '0' + client_id;
    msg[MSG_SIZE - 1] = '\0';
}

int main() {
    srand(time(NULL));

    int fd = shm_open(QUEUE_NAME, O_RDWR, 0666);
    if (fd == -1) {
        perror("shm_open");
        exit(1);
    }

    struct cbuff *cbuff = mmap(NULL, sizeof(struct cbuff), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (cbuff == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }

    sem_t *sem = sem_open(SEM_NAME, 0);
    if (sem == SEM_FAILED) {
        perror("sem_open");
        exit(1);
    }

    for (int i = 0; i < CLIENTS; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            srand(time(NULL) + i); 
            while (1) {
                char msg[MSG_SIZE];
              
                generate_random_message(msg,i);

                
                sem_wait(sem);
                int result = cbuff_push(msg, cbuff);
                sem_post(sem);
                if (result == -1) {
                    printf("Client %d: Buffer is full, message not sent: %s\n", i, msg);
                } else {
                    printf("Client %d: Message sent: %s\n", i, msg);
                }

                sleep(rand() % 30 + 2);  // sleep 1-5 sec
            }
        }
    }

    while (wait(NULL) > 0);

    sem_close(sem);
    munmap(cbuff, sizeof(struct cbuff));

    return 0;
}
