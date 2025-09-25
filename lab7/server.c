#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <mqueue.h> 
#include <string.h>
#include <signal.h>



#define MAX_CLIENTS 10
#define QUEUE_NAME "/server_queue"



void handle_ctrl_c(int sig)
{
    printf("CTRL+C pressed. Exiting...\n");
    mq_unlink(QUEUE_NAME);
    exit(0);    
}



int main()
{
    signal(SIGINT, handle_ctrl_c);
    char* klient_list[MAX_CLIENTS];
    int cur_new_client=0;
    mqd_t s_queue=mq_open(QUEUE_NAME, O_CREAT | O_RDONLY, 0644, NULL);
    if(s_queue==-1)
    {
        perror("mq_open");
        mq_close(s_queue);
        mq_unlink(QUEUE_NAME);
        exit(1);
    }
    while(1)
    {
        struct mq_attr attr;
        mq_getattr(s_queue, &attr);
        long msg_size = attr.mq_msgsize;
        char *massage=malloc(msg_size*sizeof(char));
        ssize_t size=mq_receive(s_queue, massage, msg_size, NULL);
        printf("Message received: %s\n", massage);
        
        if(size==-1)
        {
            perror("mq_receive");
            
            continue;
        }
        char command[5];
        strncpy(command, massage, 4);
        command[4]='\0';
        if(strcmp(command, "INIT")==0)
        {

            if(cur_new_client>=MAX_CLIENTS)
            {
                printf("MAX_CLIENTS");
                continue;
            
            }

            char *client_key=strrchr(massage, ' ');
            if(client_key==NULL)
            {
                perror("strrchr");
                continue;
                
            }
            for(int i=0; i<cur_new_client; i++)
            {
                if(strcmp(klient_list[i], client_key+1)==0)
                {
                    perror("Client already exists");
                    continue;
                    
                }
                
            }

            klient_list[cur_new_client]=malloc(100*sizeof(char));
            if(klient_list[cur_new_client]==NULL)
            {
                perror("malloc");
                continue;
                
            }
            strncpy(klient_list[cur_new_client], client_key+1, 100);
            klient_list[cur_new_client][99]='\0';
            mqd_t c_queue=mq_open(klient_list[cur_new_client], O_WRONLY);
            if(c_queue==-1)
            {
                perror("client queue open");
                free(klient_list[cur_new_client]);
                continue;
                
            }
            char *client_id=malloc(20*sizeof(char));
            if(client_id==NULL)
            {
                perror("malloc");
                free(klient_list[cur_new_client]);
                continue;
                
            }
            snprintf(client_id, 20, "%d", cur_new_client);
           
            if(mq_send(c_queue, client_id, 20, 0)==-1)
            {
                perror("mq_send client id");
                free(client_id);
                free(klient_list[cur_new_client]);
                continue;
                
            }
            free(client_id);
            cur_new_client++;
        }
        else
        {
            char command[10];
            strncpy(command, massage, 9);
            command[9]='\0';
            char *client_key_char=strtok(command, " ");
            if(client_key_char==NULL)
            {
                perror("strtok");
                continue;
                
            }
            int client_key=atoi(client_key_char);
            char *massage_part=strchr(massage, ' ');
            if(massage_part==NULL)
            {
                perror("strchr");
                continue;
                
            }
            massage_part++;
            
            for(int i=0; i<cur_new_client; i++)
            {
                if(i==client_key)
                {
                    continue;
                    
                }
                mqd_t c_queue=mq_open(klient_list[i], O_WRONLY);
                if(c_queue==-1)
                {
                    perror("mq_open");
                    continue;
                    
                }
                if(mq_send(c_queue, massage_part, strlen(massage_part), 0)==-1)
                {
                    perror("mq_send");
                    mq_close(c_queue);
                    continue;
                    
                }
                mq_close(c_queue);
            }
            



        }
        free(massage);
       
        



    }
    for(int i=0; i<cur_new_client; i++)
    {
        free(klient_list[i]);
        
    }

    
    return 0;









}
