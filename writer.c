#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <limits.h>

static ssize_t write_all(int fd, const void *buf, size_t n) {
    const char *p = (const char *)buf;
    size_t left = n;
    while (left > 0) {
        ssize_t w = write(fd, p, left);
        if (w < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        left -= (size_t)w;
        p    += w;
    }
    return (ssize_t)n;
}
static int parse_fd(const char *s, int *out) {
    char *end = NULL;
    long v = strtol(s, &end, 10);
    if (!s || *s == '\0' || *end != '\0') return 0;
    if (v < 0 || v > INT_MAX) return 0;
    *out = (int)v;
    return 1;
}
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <open-file-descriptor>\n", argv[0]);
        return 2;
    }
    int fd = -1;
    if (!parse_fd(argv[1], &fd)) {
        fprintf(stderr, "Invalid file descriptor: %s\n", argv[1]);
        return 3;
    }
    const char *msg = "Hello from writer!\n";
    size_t len = strlen(msg);
    if (len > 255) {
        fprintf(stderr, "Message too long (%zu), must be <= 255 bytes.\n", len);
        return 4;
    }
    if (write_all(fd, msg, len) < 0) {
        fprintf(stderr, "write() failed: %s\n", strerror(errno));
        return 5;
    }
    if (close(fd) < 0) {
        fprintf(stderr, "close() failed: %s\n", strerror(errno));
        return 6;
    }
    _exit((unsigned char)len);
}

