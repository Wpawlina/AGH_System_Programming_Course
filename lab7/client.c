#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <mqueue.h> 
#include <string.h>
#include <time.h>  
#include <signal.h>





#define QUEUE_NAME "/server_queue"


int random_number;

void handle_ctrl_c(int sig)
{
    char client_queue_name[20];
    snprintf(client_queue_name, sizeof(client_queue_name), "/client_queue_%d", random_number);
    printf("CTRL+C pressed. Exiting...\n");
    mq_unlink(client_queue_name);
    exit(0);    
}




int main()
{
    srand(time(NULL));
    random_number=rand()%10000;
    signal(SIGINT, handle_ctrl_c);
    char client_queue_name[20];
    snprintf(client_queue_name, sizeof(client_queue_name), "/client_queue_%d", random_number);

    mqd_t c_queue=mq_open(client_queue_name, O_CREAT | O_RDONLY, 0644, NULL);
    if(c_queue==-1)
    {
        perror("client queue open");
        exit(1);
    }
    mqd_t s_queue=mq_open(QUEUE_NAME, O_WRONLY, 0644, NULL);
    if(s_queue==-1)
    {
        perror("server queue open");
        mq_close(c_queue);
        mq_unlink(client_queue_name);
        exit(1);
    }

   

    struct mq_attr attr_cq;
    mq_getattr(s_queue, &attr_cq);
    long msg_size_cq = attr_cq.mq_msgsize;


    char init_message[100];

    snprintf(init_message, sizeof(init_message), "INIT %s", client_queue_name);
    if( mq_send(s_queue, init_message, sizeof(init_message), 0)==-1)
    {
        perror("mq_send init message");
        mq_close(c_queue);
        mq_unlink(client_queue_name);
        exit(1);
    }
    char client_id[20];
    ssize_t size=mq_receive(c_queue, client_id,msg_size_cq, NULL);
    if(size==-1)
    {
        perror("mq_receive client id");
        mq_close(c_queue);
        mq_unlink(client_queue_name);
        exit(1);
    }
    client_id[size]='\0';

    pid_t pid=fork();
    if(pid==-1)
    {
        perror("fork");
        mq_close(c_queue);
        mq_unlink(client_queue_name);
        exit(1);
    }

    if(pid==0)
    {
        while(1==1)
        {
            char message[300];
            ssize_t size=mq_receive(c_queue, message, msg_size_cq, NULL);
            if(size==-1)
            {
                perror("mq_receive message");
                mq_close(c_queue);
                mq_unlink(client_queue_name);
                exit(1);
            }
            message[size]='\0';
            printf("%s\n", message);
        }

    }
    else
    {
        char c_message[300];
        while(1==1)
        {
            fgets(c_message, sizeof(c_message), stdin);
            char *newline = strchr(c_message, '\n');
            if (newline != NULL) {
                *newline = '\0'; 
            }
            char full_message[320];
            snprintf(full_message, sizeof(full_message), "%s %s", client_id, c_message);
            if(mq_send(s_queue, full_message, sizeof(full_message), 0)==-1)
            {
                perror("mq_send message");
                mq_close(c_queue);
                mq_unlink(client_queue_name);
                exit(1);
            }
        }

    }
    return 0;
}