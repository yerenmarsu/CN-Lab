#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
int main()
{
    int sockfd, newsockfd, n, i, j;
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t addr_size;
    int matrix[10][10];
    char result[30];
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(9000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(sockfd, 5);
    printf("Server waiting for connection...\n");
    addr_size = sizeof(clientAddr);
    newsockfd = accept(sockfd, (struct sockaddr*)&clientAddr, &addr_size);
    recv(newsockfd, &n, sizeof(int), 0);
    recv(newsockfd, matrix, sizeof(matrix), 0);
    int upper = 1, lower = 1, diagonal = 1;
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            if(i > j && matrix[i][j] != 0)
                upper = 0;
            if(i < j && matrix[i][j] != 0)
                lower = 0;
            if(i != j && matrix[i][j] != 0)
                diagonal = 0;
        }
    }
    if(diagonal)
        strcpy(result, "Diagonal Matrix");
    else if(upper)
        strcpy(result, "Upper Triangular Matrix");
    else if(lower)
        strcpy(result, "Lower Triangular Matrix");
    else
        strcpy(result, "Normal Matrix");
    send(newsockfd, result, sizeof(result), 0);
    close(newsockfd);
    close(sockfd);
    return 0;
}
