#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>

static void die(const char *msg)
{
    fprintf(stderr, "%s: %s\n", msg, strerror(errno));
    exit(1);
}
int main(void)
{
    const char *path = "output.txt";
    int fd = open(path, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0)
        die("open");
    pid_t pid = fork();
    if (pid < 0)
        die("fork");
    if (pid == 0)
    {
        char fdstr[32];
        snprintf(fdstr, sizeof(fdstr), "%d", fd);
        execl("./writer", "writer", fdstr, (char *)NULL);
        fprintf(stderr, "exec ./writer failed: %s\n", strerror(errno));
        _exit(127);
    }
    int status = 0;
    if (waitpid(pid, &status, 0) < 0)
        die("waitpid");
    if (close(fd) < 0)
        die("close write fd");
    if (!WIFEXITED(status))
    {
        fprintf(stderr, "writer terminated abnormally.\n");
        exit(2);
    }
    int bytes_from_child = WEXITSTATUS(status);
    int rfd = open(path, O_RDONLY);
    if (rfd < 0)
        die("open read");
    printf("=== Contents of %s ===\n", path);
    char buf[512];
    ssize_t n;
    while ((n = read(rfd, buf, sizeof(buf))) > 0)
    {
        if (fwrite(buf, 1, (size_t)n, stdout) != (size_t)n)
        {
            fprintf(stderr, "fwrite failed.\n");
            close(rfd);
            exit(3);
        }
    }
    if (n < 0)
        die("read");
    if (close(rfd) < 0)
        die("close read fd");
    printf("\n=== Bytes reported by child exit status: %d ===\n", bytes_from_child);
    return 0;
}