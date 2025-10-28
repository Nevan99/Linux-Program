#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>


static void die(const char *s){perror(s); exit(1);}

int main(int argc, char **argv){
    if (argc != 3){
        fprintf(stderr, "Usage: %s filename \"Text\"\n", argv[0]);
        return 2;
    }

    const char *fn = argv[1];
    const char *text = argv[2];

    size_t len = strlen(text);
    char *buf = malloc(len+2);
    if (!buf) die("malloc");
    memcpy(buf, text, len);
    buf[len] = '\n';
    buf[len+1] = '\0';
    int fd = open(fn, O_WRONLY | O_APPEND | O_CREAT, 0644);
    if (fd < 0){
        die("open");
    }
    ssize_t w = write(fd, buf, len + 1);
    if (w < 0){
        die("write");
    }
    if ((size_t)w != len + 1){
        fprintf(stderr, "Short write\n");
        close(fd);
        free(buf);
        return 3;
    }
    close(fd);
    free(buf);
    return 0;

 }
