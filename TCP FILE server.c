#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
int main()
{
    int s, c;
    char file[100], buf[1024];
    struct sockaddr_in a;
    FILE *fp;
    s = socket(AF_INET, SOCK_STREAM, 0);
    a.sin_family = AF_INET;
    a.sin_port = htons(2800);
    a.sin_addr.s_addr = INADDR_ANY;
    bind(s, (struct sockaddr *)&a, sizeof(a));
    listen(s, 5);
    printf("Server waiting...\n");
    while (1)
    {
        c = accept(s, NULL, NULL);
        if (fork() == 0)
        {
            close(s);
            recv(c, file, sizeof(file), 0);
            fp = fopen(file, "r");
            if (fp == NULL)
            {
                printf("File %s not found\n", file);
                sprintf(buf, "PID: %d\nFile not found\n", getpid());
                send(c, buf, strlen(buf), 0);
            }
            else
            {
                printf("File %s found\n", file);
                sprintf(buf, "PID: %d\n", getpid());
                send(c, buf, strlen(buf), 0);
                while (fgets(buf, sizeof(buf), fp))
                {
                    send(c, buf, strlen(buf), 0);
                }
                fclose(fp);
            }
            close(c);
            return 0;
        }
        close(c);
    }
    close(s);
    return 0;
}
