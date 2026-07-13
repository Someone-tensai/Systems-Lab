#include <stdio.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#define PORT 3000
int main()
{

    // 1. Create a server_socket  
    int server_socket;
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(server_socket < 0) {
        perror("server_socket Creation Failed");
        exit(EXIT_FAILURE);
    }

    // 2. Define server_socket Address with Network family, type and port
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    int hex = 0x7F000001;
    address.sin_addr.s_addr = htonl(hex);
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

    // 4. Listen to Incoming Connections (Enter Listening Mode)
    if(listen(server_socket,5) < 0){
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // 5. Accept connections from client using accept
    int addr_len = sizeof(address);
    int client_socket = accept(server_socket, (struct sockaddr*)&address, &addr_len);
    if(client_socket < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    // Read Data
    char input_buffer[1024] = {0};
    read(client_socket, input_buffer, 1024-1);
    printf("Msg From Client: %s\n", input_buffer);

    // Write Data
    char *data = "Hello Client bro!";
    send(client_socket, data, strlen(data), 0);

    close(client_socket);
    close(server_socket);

    return 0;
}