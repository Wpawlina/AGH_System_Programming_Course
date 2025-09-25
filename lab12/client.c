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

int client_fd;
#define NAME_SIZE 50
char client_name[NAME_SIZE];
const int MESSAGE_SIZE = 1024;


void* reciver(void* arg)
{
    while(1)
    {
        char buffer[MESSAGE_SIZE];
        ssize_t bytes_read = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

        if(bytes_read>0)
        {
            buffer[bytes_read] = '\0'; 
            if(strncmp(buffer,"PING",4)==0)
            {
                send(client_fd, "ALIVE", 5, 0);
            }
            else{
                printf("Received from server: %s\n", buffer);
                fflush(stdout);
            }
            
        }
        


    }
}


void handle_ctrl_c()
{
    printf("Exiting client...\n");
    send(client_fd, "STOP", 4, 0);
    close(client_fd);
    exit(0);
}


int main(int argc,char* argv[])
{
    if(argc < 4) {
        printf("Invalid arguments");
        return 1;
    }

    strcpy(client_name, argv[1]);
    const char* server_ip = argv[2];
    int server_port = atoi(argv[3]);
    if (strlen(server_ip) < 7 || strlen(server_ip) > 15) {
        printf("Invalid IP address format\n");
        return 1;
    }
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server_port);
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("Invalid address");
        return 1;
    }
   
    client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd < 0) {
        perror("Socket creation failed");
        return 1;
    }
    
    if (connect(client_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(client_fd);
        return 1;
    }

    printf("Connected to server %s:%d\n", server_ip, server_port);
    char name_message[MESSAGE_SIZE];
    snprintf(name_message, sizeof(name_message), "NAME %s", client_name);
    send(client_fd, name_message, strlen(name_message), 0);
    

    pthread_t reciver_thread;
    pthread_create(&reciver_thread, NULL, reciver, NULL);
    char buffer[MESSAGE_SIZE];
    signal(SIGINT, handle_ctrl_c);
    while (fgets(buffer, sizeof(buffer), stdin)) {
        buffer[strcspn(buffer, "\n")] = 0; 
        send(client_fd, buffer, strlen(buffer), 0);
        
    }
    
    pthread_join(reciver_thread, NULL);
    shutdown(client_fd, SHUT_RDWR);
    close(client_fd);
    printf("Client disconnected.\n");
    return 0;

    


    


    
    

}