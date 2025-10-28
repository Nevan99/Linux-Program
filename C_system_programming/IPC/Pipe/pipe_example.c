#include <stdio.h>
#include <string.h>
#include <unistd.h>


int main(){
    int fd[2];
    pipe(fd);

    if (fork()==0){
        close(fd[1]);
        char buf[100];
        read(fd[0], buf, sizeof(buf));
        printf("Child received: %s\n", buf);

    }else{
        close(fd[0]);
        char msg[] = "Hello from parent!";
        write(fd[1], msg, strlen(msg) + 1);
    }
    return 0;
}