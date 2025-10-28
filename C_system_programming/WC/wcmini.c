#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <ctype.h>
#include <errno.h>
#include <string.h>


#define BUF_SIZE 8192

int main(int argc, char **argv){
    int fd = STDIN_FILENO;
    if (argc > 1 && strcmp(argv[1], "-") != 0){
        fd = open(argv[1],O_RDONLY);
        if (fd < 0){perror("open"); return 2;}
    }

    char buf[BUF_SIZE];
    unsigned long lines = 0, words = 0, bytes = 0;
    int in_word = 0;
    while (1){
        ssize_t r = read(fd, buf, sizeof(buf));
        if(r < 0){
            if (errno != EINTR) continue;
            perror("read"); return 3;
        }
        if (r == 0) break;
        bytes += (unsigned long)r;
        for( ssize_t i = 0; i<r; ++i){
            char c = buf[i];
            if (c == '\n') ++lines;
            if(isspace((unsigned char)c)){
                if(in_word){in_word = 0;}
            }else{
                if(!in_word){in_word = 1; ++words;}
            }
        }
    }
    if (fd != STDIN_FILENO) close(fd);
    printf("%lu %lu %lu\n", lines, words, bytes );
    return 0;
}