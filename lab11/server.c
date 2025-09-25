#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/epoll.h>
#include <signal.h>
#include <time.h>
#include <arpa/inet.h>
#include <sys/types.h>

typedef struct client_t {
    int id;
    struct sockaddr_in addr;
    volatile int active;
    volatile int answered;
    char name[50];
} client_t;

#define MAX_CLIENTS  20
const int ping_interval = 20;
const int MESSAGE_SIZE = 1024;
int client_id = 0;
int client_count=0;
int NAME_SIZE = 50;
volatile int server_fd; 
volatile int epoll_fd;
client_t clients[MAX_CLIENTS];

pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;


int compare_sockaddr_in(struct sockaddr_in *a, struct sockaddr_in *b) {
    return (a->sin_family == b->sin_family) &&
           (a->sin_port == b->sin_port) &&
           (a->sin_addr.s_addr == b->sin_addr.s_addr);
}


static inline void send_to_client(struct sockaddr addr, const char *msg) {
  sendto(server_fd, msg, strlen(msg), 0, addr, sizeof(struct sockaddr_in));
}

void handle_ctrl_c()
{
    close(server_fd);
    printf("Exiting server...\n");
    exit(0);
}


void broadcast(int sender_id, const char *msg){
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].active && clients[i].id != sender_id) {
            send_to_client((struct *sockaddr)&clients[i].addr, msg);
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}


void remove_client(int fd){
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].socket == fd) {
            clients[i].active = 0;
            if(epoll_ctl(epoll_fd, EPOLL_CTL_DEL, fd, NULL)==-1)
            {
                printf("Failed to remove client %d from epoll: %s\n", clients[i].id, strerror(errno));
            }
            close(clients[i].socket);

            client_count--;
            printf("Client %d disconnected\n", clients[i].id);
            break;
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}

void handle_client_message( client_t *client, const char *msg) {
    printf("Received from client %d: %s\n", client->id, msg);
   
    if (strncmp(msg,"LIST",4)==0)
    {
        char response[MESSAGE_SIZE];
        pthread_mutex_lock(&clients_mutex);
        snprintf(response, MESSAGE_SIZE, "Active clients: ");
        for (int i = 0; i < MAX_CLIENTS; i++) { 
            if (clients[i].active) {
                char client_info[100];
                snprintf(client_info, sizeof(client_info), "%d - %s ", clients[i].id,clients[i].name);
                strcat(response, client_info);
            }
        }
        pthread_mutex_unlock(&clients_mutex);
        send_to_client((struct sockaddr*)client->addr, response);
       
        
    }
    else if (strncmp(msg,"2ALL ",5)==0)
    {
        char response[MESSAGE_SIZE];
        snprintf(response, MESSAGE_SIZE, "Client %s says: %s", client->name, msg + 5);
        broadcast(client->id, response);
        
    }
    else if (strncmp(msg, "2ONE ", 5) == 0) {
        int target_id;
        char *space = strchr(msg + 5, ' ');
        if (space != NULL) {
            *space = '\0';
            target_id = atoi(msg + 5);
            char *content = space + 1;

            char response[MESSAGE_SIZE];
            pthread_mutex_lock(&clients_mutex);
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (clients[i].id == target_id && clients[i].active) {
                    snprintf(response, MESSAGE_SIZE, "Client %s says to you: %s", client->name, content);
                    send_to_client((struct sockaddr*)&clients[i].addr, response);
                    break;
                }
            }
            pthread_mutex_unlock(&clients_mutex);
        }
    }
    else if(strncmp(msg,"STOP",4)==0)
    {
        remove_client(client->socket);
        return;
    }
    else if(strncmp(msg,"ALIVE",5)==0)
    {
        client->answered = 1;
        printf("Client %d is alive\n", client->id);
    }
    else
    {
        printf("Unknown command from client %d: %s\n", client->id, msg);
    }
   
   
   
}

void* pinger(void* arg)
{
    while(1)
    {
        sleep(ping_interval);
        printf("Pinging clients...\n");
        pthread_mutex_lock(&clients_mutex);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].active && !clients[i].answered) {
                pthread_mutex_unlock(&clients_mutex);
                remove_client(clients[i].socket);
                pthread_mutex_lock(&clients_mutex);
                printf("Client %d did not respond, removing from active clients\n", clients[i].id);
            }
            else if (clients[i].active) {
                send_to_client((struct sockaddr*)&clients[i].addr, "PING");
                printf("Sent PING to client %d\n", clients[i].id);
                clients[i].answered = 0;
            }   
        }
        pthread_mutex_unlock(&clients_mutex);
    }

}


int main(int argc,char *argv[])
{
    if(argc != 3)
    {
        printf("Invalid arguments");
        return 1;
    }
    char *ip = argv[1];
    if (strlen(ip) < 7 || strlen(ip) > 15) {
        printf("Invalid IP address format\n");
        return 1;
    }
    int port = atoi(argv[2]);
    server_fd= socket(AF_INET, SOCK_DGRAM, 0);
  
    fcntl(server_fd, F_SETFL, O_NONBLOCK);
    signal(SIGINT, handle_ctrl_c);

    if (server_fd < 0) {
        perror("Socket creation failed");
        return 1;
    }
    
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(ip);
    addr.sin_port = htons(port);
    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        return 1;
    }
   
    
    pthread_t pinger_thread;
    if(pthread_create(&pinger_thread, NULL, pinger, NULL)==-1)
    {
        printf("Failed to create pinger thread\n");
        close(server_fd);
        return 1;
    }

    epoll_fd = epoll_create1(0);
    if (epoll_fd < 0) {
        perror("Epoll create failed");
        close(server_fd);
        return 1;
    }
    struct epoll_event event;
    event.events = EPOLLIN;
    event.data.fd = server_fd;
    if(epoll_ctl(epoll_fd, EPOLL_CTL_ADD, server_fd, &event)==-1)
    {
        printf("Epoll control failed\n");
        close(server_fd);
        close(epoll_fd);
        return 1;
    }
    printf("Server started on %s:%d\n", ip, port);

    struct epoll_event events[MAX_CLIENTS];

    while(1)
    {
        int nfds = epoll_wait(epoll_fd, events, MAX_CLIENTS, -1);
        if (nfds < 0) {
            perror("Epoll wait failed");
            break;
        }
        for (int i=0;i<nfds;i++)
        {
            if(events[i].data.fd==server_fd)
            {
                struct sockaddr_in client_addr; 
                socklen_t addr_len = sizeof(client_addr);
                char buffer[MESSAGE_SIZE];
                ssize_t len = recvfrom(server_fd, buffer, sizeof(buffer) - 1, 0, (struct sockaddr*)&client_addr, &addr_len);
                if(len>0)
                {
                    buffer[len] = '\0'; 
                    printf("Received message from client: %s\n", buffer);


                }
                else
                {
                    perror("recvfrom failed");
                    continue;
                }
                int new_client=1;
                pthread_mutex_lock(&clients_mutex);
                    for (int j = 0; j < MAX_CLIENTS; j++) {
                        if (compare_sockaddr_in(&clients[j].addr, &client_addr) && clients[j].active) {
                            new_client = 0;
                            break;
                        }
                    }
                    if(new_client){
                        if (client_count + 1 >= MAX_CLIENTS) {
                            printf("Max clients reached, rejecting new connection\n");
                            pthread_mutex_unlock(&clients_mutex);
                            continue;
                        }
                         
                        if(strncmp(msg, "NAME", 4) == 0) {
                          
                            for (int j = 0; j < MAX_CLIENTS; j++) {
                                if (!clients[j].active) {
                                    clients[j].id = id;
                                    clients[j].addr= client_addr;
                                    clients[j].active = 1;
                                    clients[j].answered = 0;
                                    clients[j].name[0] = '\0'; 
                                    strncpy(&clients[j].name, msg + 5, NAME_SIZE - 1);
                                    clients[j].name[NAME_SIZE - 1] = '\0';
                                    client_count++;
                                    printf("Client %d connected\n", id);
                                    break;
                                }
                            }
                        } 
                       

                    }
                    else
                    {
                        for (int j = 0; j < MAX_CLIENTS; j++) {
                        if (compare_sockaddr_in(&clients[j].addr, &client_addr) && clients[j].active) {
                            pthread_mutex_unlock(&clients_mutex);
                            handle_client_message((struct client_t*)&clients[j], buffer);
                            pthread_mutex_lock(&clients_mutex);
                            new_client = 0;
                            break;
                        }
                    }

                    }
                pthread_mutex_unlock(&clients_mutex);
            }
            
        }


    }
    close(server_fd);
    close(epoll_fd);
    pthread_join(pinger_thread, NULL);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].active) {
            close(clients[i].socket);
        }
    }
    pthread_mutex_destroy(&clients_mutex);
    printf("Server stopped.\n");


    return 0;

}








