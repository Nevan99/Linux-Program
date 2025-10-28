#include<stdio.h>

int main(){
    #if __STDC__VERSION__ >= 201710L
        printf("We are using C18!\n");
    #elif __STDC__VERSION__ >= 201112L
        printf("e are using C11!\n");
    #elif __STDC__VERSION__ >= 199901L
        printf("We are using C99!\n");
    #else
        printf("We are using C89/C90!\n");
    #endif
    return 0;
    
}