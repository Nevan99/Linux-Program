#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/wait.h>

#define MAX_LINE 1024
#define MAX_ARGS 64
void parse_commnad(char *line, char **args){
    int i = 0;
    args[i] = strtok(line, " \t\n");
    while (args[i] != NULL && i < MAX_ARGS - 1){
        args[++i] = strtok(NULL, " \t\n");
    }
    args[i] = NULL;
}
int main(){
    char line[MAX_LINE];
    char *args[MAX_ARGS];

    while (1){
        printf("mini-shell> ");
        if (fgets(line, MAX_LINE, stdin)){
            break; //EOF
        }
        if(line[0] == '\n') continue;

        parse_commnad(line, args);

        if (args[0] == NULL) continue;

        if (strcmp(args[0], "exit") == 0) {
            break;
        } else if (strcmp(args[0], "help") == 0) {
            printf("Supported commands: exit, help, clear, and any system command\n");
            continue;
        } else if (strcmp(args[0], "clear") == 0) {
            system("clear");
            continue;
        } else if (strcmp(args[0], "ls") == 0){
            system("ls")
        }
        pid_t pid = fork();
        if(pid < 0){
            perror("fork");
            continue;
        }else if (pid == 0){
            execvp(args[0], args);
            perror("execvp");
            exit(1);
        }else{
            int status;
            waitpid(pid, &status, 0);
        }
        
    }
    return 0;
    
}