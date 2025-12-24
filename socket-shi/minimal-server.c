// server.c
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int server = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port = htons(9000),
        .sin_addr.s_addr = INADDR_ANY
    };

    bind(server, (struct sockaddr *)&addr, sizeof(addr));
    listen(server, 1);

    int client = accept(server, NULL, NULL);

    char msg[50];
    recv(client, msg, sizeof(msg), 0);
    printf("Client: %s\n", msg);

    send(client, "Hello from server", 18, 0);

    close(client);
    close(server);
    return 0;
}
