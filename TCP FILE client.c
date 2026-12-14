#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    int s, n;
    char file[100], buf[1024];
    struct sockaddr_in a;
    s = socket(AF_INET, SOCK_STREAM, 0);
    a.sin_family = AF_INET;
    a.sin_port = htons(2800);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");
    connect(s, (struct sockaddr *)&a, sizeof(a));
    printf("Enter filename: ");
    scanf("%s", file);
    send(s, file, strlen(file) + 1, 0);
    while ((n = recv(s, buf, sizeof(buf) - 1, 0)) > 0)
    {
        buf[n] = '\0';
        printf("%s", buf);
    }
    close(s);
    return 0;
}
