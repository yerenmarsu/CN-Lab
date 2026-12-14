#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <arpa/inet.h>
int main()
{
    int sockfd, n, i, j;
    struct sockaddr_in serverAddr;
    int matrix[10][10];
    char result[30];
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(9000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    connect(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    printf("Enter order of matrix: ");
    scanf("%d", &n);
    srand(time(0));
    printf("\nGenerated Matrix:\n");
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            matrix[i][j] = rand() % 50 + 1;
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }
    send(sockfd, &n, sizeof(int), 0);
    send(sockfd, matrix, sizeof(matrix), 0);
    recv(sockfd, result, sizeof(result), 0);
    printf("\nMatrix Type: %s\n", result);
    close(sockfd);
    return 0;
}
