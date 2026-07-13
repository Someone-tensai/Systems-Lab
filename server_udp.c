#include <stdio.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#define PORT 3000
int main()
{

    // 1. Create a server_socket  
    int server_socket;
    server_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if(server_socket < 0) {
        perror("server_socket Creation Failed");
        exit(EXIT_FAILURE);
    }

    // 2. Define server_socket Address with Network family, type and port
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    inet_pton(AF_INET, "127.0.0.1", &address.sin_addr);
    address.sin_port = htons(PORT);

    // Set reuseaddr to prevent the socket from staying in TIME_WAIT
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // 3. Bind the server_socket to that address
    int status = bind(server_socket, (struct sockaddr*)&address, sizeof(address));
    if(status < 0)
    {
        perror("server_socket Binding Failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in client_addr;

    // Read Data
    char input_buffer[1024] = {0};
    int length = sizeof(client_addr);
    recvfrom(server_socket, input_buffer, 1024-1, 0, (struct sockaddr*)&client_addr, &length);
    printf("Msg From Client: %s\n", input_buffer);

    // Write Data
    char *data = "Hello Client bro!";
    sendto(server_socket, data, strlen(data), 0, (struct sockaddr*)&client_addr, sizeof(client_addr));

    close(server_socket);

    exit(1);
    return 0;
}