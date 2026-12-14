#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
int main() {
    int sockfd;
    char buffer[1024];
    struct sockaddr_in server_addr;
    socklen_t len = sizeof(server_addr);
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(2800);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    strcpy(buffer, "TIME");
    sendto(sockfd, buffer, strlen(buffer), 0,
           (struct sockaddr *)&server_addr, len);
    recvfrom(sockfd, buffer, sizeof(buffer), 0,
             (struct sockaddr *)&server_addr, &len);
    printf("Server Time: %s\n", buffer);
    close(sockfd);
    return 0;
}
