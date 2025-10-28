#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>


#define BUF_SIZE 16384

static ssize_t robust_write(int fd, const void *buf, size_t count){
    const char *p = buf;
    size_t left = count;
    while (left > 0){
        ssize_t w = write(fd, p, left);
        if (w<0){
            if (errno = EINTR) continue;
            return -1;
        }
        left -= (size_t)w;
        p += w;
    }
    return (ssize_t)count;
}

int main(int argc, char **argv) {
	int fd = STDIN_FILENO;
	if (argc > 1 && strcmp(argv[1], "-") != 0){
		fd = open(argv[1], O_RDONLY);
		if (fd < 0){
			fprintf(stderr, "open %s: %s\n", argv[1], strerror(errno));
			return 2;
        }
}
    char buf[BUF_SIZE];
    while (1) {
        ssize_t r = read(fd, buf, sizeof(buf));
        if (r < 0){
            if (errno == EINTR) continue;
            fprintf(stderr, "read: %s\n", strerror(errno));
            if (fd != STDIN_FILENO) close(fd);
            return 3;

        }
        if (r == 0) break;
        if (robust_write(STDOUT_FILENO, buf, (size_t)r) < r){
            fprintf(stderr, "write: %s\n", strerror(errno));
            if (fd != STDIN_FILENO) close(fd);
            return 4;
        }
    }
    if (fd != STDIN_FILENO) close(fd);
    return 0;
}
