#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

int main() {
    int sockfd;
    char buffer[1024];
    struct sockaddr_in server_addr, client_addr;
    socklen_t len = sizeof(client_addr);
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(2800);
    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    printf("UDP Time Server running...\n");
    while (1) {
        recvfrom(sockfd, buffer, sizeof(buffer), 0,
                 (struct sockaddr *)&client_addr, &len);
        if (fork() == 0) {
            time_t t;
            time(&t);
            strcpy(buffer, ctime(&t));
            sendto(sockfd, buffer, strlen(buffer) + 1, 0,
                   (struct sockaddr *)&client_addr, len);
            close(sockfd);
            exit(0);
        }
    }
    close(sockfd);
    return 0;
}
