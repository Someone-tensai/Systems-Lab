#include <stdio.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
#define PORT 3000

int main()
{
    // Create Client Socket
    int client_socket; 
    client_socket = socket(AF_INET, SOCK_DGRAM, 0);

    if(client_socket < 0){
        perror("Socket Creation Error");
        return -1;
    }


    // Define Server's Port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    server_addr.sin_port = htons(PORT);


    // Send Data
    char* hello = "Hello Server";
    sendto(client_socket, hello , strlen(hello), 0, (struct sockaddr*)(&server_addr) , sizeof(server_addr));

    char buffer[1024] = {0};
    socklen_t len = sizeof(server_addr);

    int inp = recvfrom(client_socket, buffer, 1024-1, 0, (struct sockaddr*)(&server_addr) , &len);
    printf("Msg From Server: %s\n", buffer);

    close(client_socket);
    return 0;
}