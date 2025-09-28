#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <errno.h>
#include <string.h>

static void leakMemory(void)
{
    int *buf = (int *)malloc(100 * sizeof(int));
    if (!buf)
    {
        fprintf(stderr, "[memleaks] malloc failed: %s\n", strerror(errno));
        return;
    }
    for (int i = 0; i < 100; i++)
        buf[i] = i;
    buf = NULL;
}
int main(void)
{
    pid_t mypid = getpid();
    printf("[memleaks] started. PID=%d\n", mypid);
    fflush(stdout);

    pid_t c = fork();
    if (c < 0)
    {
        fprintf(stderr, "[memleaks] fork failed: %s\n", strerror(errno));
        return 1;
    }
    if (c == 0)
    {
        char pidstr[32];
        snprintf(pidstr, sizeof(pidstr), "%d", (int)mypid);
        execlp("./monitor", "monitor", pidstr, (char *)NULL);

        fprintf(stderr, "[memleaks] exec ./monitor failed: %s\n", strerror(errno));
        _exit(127);
    }
    unsigned long iter = 0;
    while (1)
    {
        leakMemory();
        iter++;
        if ((iter % 10000UL) == 0)
        {
            printf("[memleaks] allocations so far: %lu\n", iter);
            fflush(stdout);
        }
        usleep(10000);
    }
    return 0;
}
