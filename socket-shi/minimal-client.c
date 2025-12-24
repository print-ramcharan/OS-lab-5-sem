// client.c
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port = htons(9000),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    connect(sockfd, (struct sockaddr *)&addr, sizeof(addr));

    send(sockfd, "Hi Server", 9, 0);

    char buffer[50];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s\n", buffer);

    close(sockfd);
    return 0;
}
