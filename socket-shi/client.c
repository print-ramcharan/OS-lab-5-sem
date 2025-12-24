// client.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[1024];
    char msg[1024];

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // server address (localhost:8080)
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        close(sockfd);
        return 1;
    }

    printf("Connected to server. Type messages (type 'exit' to quit):\n");

    while (1) {
        printf("You: ");
        if (fgets(msg, sizeof(msg), stdin) == NULL)
            break;

        // send to server
        send(sockfd, msg, strlen(msg), 0);

        if (strncmp(msg, "exit", 4) == 0)
            break;

        // receive echo from server
        int bytes = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0)
            break;

        buffer[bytes] = '\0';
        printf("Server: %s", buffer);
    }

    close(sockfd);
    return 0;
}
