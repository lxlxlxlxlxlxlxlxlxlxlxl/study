#include <sys/socket.h>
#include <netinet/in.h>
#include <error.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

void *pthread_func(void *arg)
{
    int cfd = *(int *)arg;
    while (1)
    {
        const int buf_size = 128;
        char buf[128] = {};
        int ret = recv(cfd, buf, buf_size, 0);
        if (ret == 0)
            break;
        send(cfd, buf, ret, 0);
        printf("cfd = %-3d, recv = %s\n", cfd, buf);
    }
    close(cfd);
}

int main()
{
    int lfd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(2048);
    if (bind(lfd, (struct sockaddr *)&addr, sizeof(struct sockaddr_in)) == -1)
    {
        perror("bind");
    }

    listen(lfd, 10);

    while (1)
    {
        struct sockaddr_in client_addr;
        socklen_t len = sizeof(client_addr);
        int cfd = accept(lfd, (struct sockaddr *)&client_addr, &len);

        pthread_t pid;
        pthread_create(&pid, NULL, pthread_func, &cfd);
    }

    getchar();
}