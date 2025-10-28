#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>
#include <string.h>


#define BUF_SIZE 16834

static void die(const char *msg){
    perror(msg);
    exit(EXIT_FAILURE);
}

static ssize_t robust_write(int fd, const void *buf, size_t count){
    const char *p = buf;
    size_t left = count;
     while (left > 0){
        ssize_t w = write(fd, p, left);
        if (w < 0 ){
            if (errno == EINTR) continue;
            return -1;

        }
        left -= (size_t)w;
        p += w;

     }
}

int main(int argc, char **argv) {
    if (argc != 3){
        fprintf(stderr, "Usage: %s src dst\n", argv[0]);
        return 2;
    }

    const char *src = argv[1];
    const char *dst = argv[2];

    struct stat st;
    if (stat(src, &st) < 0) die("stat src");
    if (!S_ISREG(st.st_mode)) {
        fprintf(stderr, "Source is not a regular file\n");
        return 3;
    }
    int ifd = open(src, O_RDONLY);
    if (ifd < 0) die("open src");

    int ofd = open(dst, O_CREAT | O_TRUNC | O_WRONLY, st.st_mode & 07777);
    if (ofd < 0) {
        close(ifd); die("open dst");
    }

    char buf[BUF_SIZE];
    while (1){
        ssize_t r = read(ifd, buf, sizeof(buf));
        if (r < 0) {
            if ( errno == EINTR) continue;
            die("Read");
        }
        if (r == 0) break;
        if(robust_write(ofd, buf, (size_t)r) < 0) die("write");

    }

    if (close(ifd) < 0) die("close src");
    if (close(ofd) < 0) die("close dst");


    if(chmod(dst, st.st_mode & 07777) < 0) die("chmod dst");
    return 0;
   
}