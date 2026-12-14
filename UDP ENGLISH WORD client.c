#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main()
{
    int sockfd;
    char buffer[2048];
    struct sockaddr_in serverAddr;
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    printf("Enter New Generation English Sentence:\n");
    fgets(buffer, sizeof(buffer), stdin);
    sendto(sockfd, buffer, strlen(buffer) + 1, 0,
           (struct sockaddr *)&serverAddr, sizeof(serverAddr));
    recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);
    printf("\nTranslated Sentence:\n%s\n", buffer);
    close(sockfd);
    return 0;
}
