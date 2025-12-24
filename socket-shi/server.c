// server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <arpa/inet.h>

int server_fd;  // global so signal handler can close it

void handle_sigint(int sig) {
    printf("\nSIGINT received, closing server socket...\n");
    close(server_fd);
    exit(0);
}

int main() {
    int new_socket;
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    char buffer[1024];
    int bytes_read;

    // set signal handler for Ctrl+C
    signal(SIGINT, handle_sigint);

    // create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        return 1;
    }

    // prepare address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;   // listen on all interfaces
    address.sin_port = htons(8080);         // port 8080

    // bind socket to port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind");
        close(server_fd);
        return 1;
    }

    // listen for connections
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        close(server_fd);
        return 1;
    }

    printf("Server listening on port 8080...\n");

    // accept one client
    new_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen);
    if (new_socket < 0) {
        perror("accept");
        close(server_fd);
        return 1;
    }

    printf("Client connected.\n");

    // echo loop
    while ((bytes_read = recv(new_socket, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes_read] = '\0';
        printf("Received from client: %s\n", buffer);

        // echo back the same data
        send(new_socket, buffer, bytes_read, 0);

        if (strncmp(buffer, "exit", 4) == 0)
            break;
    }

    printf("Closing connection.\n");
    close(new_socket);
    close(server_fd);
    return 0;
}
