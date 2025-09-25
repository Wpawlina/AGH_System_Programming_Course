#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <semaphore.h>
#include <sys/wait.h>

#define CBUFF_SIZE 10
#define MSG_SIZE 11
#define QUEUE_NAME "/printer_queue"
#define SEM_NAME "/printer_client_sem"
#define PRINTERS 3

struct cbuff {
    char buffor[CBUFF_SIZE][MSG_SIZE];
    volatile int out;
    volatile int len;
};

char* cbuff_pop(struct cbuff *cbuff) {
    if (cbuff->len == 0)
        return NULL;

    int temp = cbuff->out;
    cbuff->out = (cbuff->out + 1) % CBUFF_SIZE;
    cbuff->len--;

    char* message = malloc(MSG_SIZE);
    strncpy(message, cbuff->buffor[temp], MSG_SIZE);
    return message;
}

int main() {
    int fd = shm_open(QUEUE_NAME, O_CREAT | O_RDWR, 0666);
    if (fd == -1) {
        perror("shm_open");
        exit(1);
    }

    ftruncate(fd, sizeof(struct cbuff));
    struct cbuff *cbuff = mmap(NULL, sizeof(struct cbuff), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (cbuff == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }

    // Init only once (parent process)
    cbuff->out = 0;
    cbuff->len = 0;

    sem_t *sem = sem_open(SEM_NAME, O_CREAT, 0666, 1);
    if (sem == SEM_FAILED) {
        perror("sem_open");
        exit(1);
    }

    for (int i = 0; i < PRINTERS; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            while (1) {
                sem_wait(sem);
                char* message = cbuff_pop(cbuff);
                sem_post(sem);

                if (message != NULL) {
                    printf("Printer %d: Printing message: %s\n", i, message);
					sleep(10);
                    free(message);
                } else {
                    printf("Printer %d: No message. Waiting...\n", i);
                    sleep(3);
                }
            }
        }
    }

    while (wait(NULL) > 0);

    sem_close(sem);
    sem_unlink(SEM_NAME);
    munmap(cbuff, sizeof(struct cbuff));
    shm_unlink(QUEUE_NAME);

    return 0;
}
