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
    client_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(client_socket < 0){
        perror("Socket Creation Error");
        return -1;
    }


    // Define Server's Port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    server_addr.sin_port = htons(PORT);

    // Connect with the Server
    int status = connect(client_socket, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if(status < 0){
        perror("Connection Error");
        return -1;
    }

    // Send Data
    char* hello = "Hello Server";
    send(client_socket, hello , strlen(hello), 0);

    char buffer[1024] = {0};
    int inp = read(client_socket, buffer, 1024-1);
    printf("Msg From Server: %s\n", buffer);

    close(client_socket);
    return 0;
}

/*
    1. IP in dotted form both sides
    2. IP in binary form
    3. One Machine to Another Machine
    4. Socket Pair?
*/