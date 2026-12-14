#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sfd, c1, c2;
    struct sockaddr_in server;
    char msg[100];
    sfd = socket(AF_INET, SOCK_STREAM, 0);
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;
    bind(sfd, (struct sockaddr*)&server, sizeof(server));
    listen(sfd, 2);
    printf("Waiting for Client 1...\n");
    c1 = accept(sfd, NULL, NULL);
    printf("Waiting for Client 2...\n");
    c2 = accept(sfd, NULL, NULL);
    printf("Both clients connected.\n");
    while (1) {
        recv(c1, msg, sizeof(msg), 0);
        send(c2, msg, strlen(msg) + 1, 0);
        recv(c2, msg, sizeof(msg), 0);
        send(c1, msg, strlen(msg) + 1, 0);
    }
    close(c1);
    close(c2);
    close(sfd);
    return 0;
}
