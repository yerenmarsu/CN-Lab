#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sock;
    struct sockaddr_in server;
    char msg[100];
    sock = socket(AF_INET, SOCK_STREAM, 0);
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);
    connect(sock, (struct sockaddr*)&server, sizeof(server));
    while (1) {
        printf("Enter message: ");
        fgets(msg, sizeof(msg), stdin);
        send(sock, msg, strlen(msg) + 1, 0);
        recv(sock, msg, sizeof(msg), 0);
        printf("Received: %s", msg);
    }
    close(sock);
    return 0;
}
