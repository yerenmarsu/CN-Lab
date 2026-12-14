#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

void replaceWord(char *str, char *oldWord, char *newWord)
{
    char buffer[2048];
    char *pos;

    while ((pos = strstr(str, oldWord)) != NULL)
    {
        buffer[0] = '\0';
        strncat(buffer, str, pos - str);
        strcat(buffer, newWord);
        strcat(buffer, pos + strlen(oldWord));
        strcpy(str, buffer);
    }
}

int main()
{
    int sockfd;
    char buffer[2048];
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t len = sizeof(clientAddr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    bind(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr));

    printf("UDP Server Waiting...\n");
    recvfrom(sockfd, buffer, sizeof(buffer), 0,
             (struct sockaddr *)&clientAddr, &len);
    printf("Received:\n%s\n", buffer);
    replaceWord(buffer, "tbh", "to be honest");
    replaceWord(buffer, "ig", "I guess");
    replaceWord(buffer, "tbf", "to be fair");
    replaceWord(buffer, "atm", "at the moment");
    replaceWord(buffer, "irl", "in real life");
    replaceWord(buffer, "lol", "laughing out loud");
    replaceWord(buffer, "asap", "as soon as possible");
    replaceWord(buffer, "omg", "oh my God");
    replaceWord(buffer, "ttyl", "talk to you later");
    replaceWord(buffer, "idk", "I don't know");
    replaceWord(buffer, "nvm", "never mind");
    replaceWord(buffer, "idc", "I don't care");
    sendto(sockfd, buffer, strlen(buffer) + 1, 0,
           (struct sockaddr *)&clientAddr, len);
    close(sockfd);
    return 0;
}
