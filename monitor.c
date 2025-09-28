#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <ctype.h>
#include <string.h>
#include <errno.h>
#include <time.h>

static int is_digits(const char *s)
{
    if (!s || !*s)
        return 0;
    for (const char *p = s; *p; ++p)
        if (!isdigit((unsigned char)*p))
            return 0;
    return 1;
}
static void timestamp_line(void)
{
    time_t t = time(NULL);
    struct tm tm;
    localtime_r(&t, &tm);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
    printf("\n[monitor] ===== %s =====\n", buf);
    fflush(stdout);
}
int main(int argc, char **argv)
{
    if (argc != 2 || !is_digits(argv[1]))
    {
        fprintf(stderr, "Usage: %s <memleaks-pid>\n", argv[0]);
        return 2;
    }
    const char *pidstr = argv[1];
    printf("[monitor] monitoring PID=%s (pmap every 5s). Press Ctrl+C to stop monitor only.\n", pidstr);
    fflush(stdout);
    while (1)
    {
        timestamp_line();
        pid_t c = fork();
        if (c < 0)
        {
            fprintf(stderr, "[monitor] fork failed: %s\n", strerror(errno));
            return 3;
        }
        if (c == 0)
        {
            execlp("pmap", "pmap", "-x", pidstr, (char *)NULL);
            fprintf(stderr, "[monitor] exec pmap failed: %s\n", strerror(errno));
            _exit(127);
        }
        int status = 0;
        if (waitpid(c, &status, 0) < 0)
        {
            fprintf(stderr, "[monitor] waitpid failed: %s\n", strerror(errno));
            return 4;
        }
        if (!WIFEXITED(status))
        {
            fprintf(stderr, "[monitor] pmap terminated abnormally.\n");
        }
        sleep(5);
    }
}
