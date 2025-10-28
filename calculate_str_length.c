#include<stdio.h>
int calculatelength(char*);

int main(){
    char str1[25];
    int l;
    printf("Input a string: ");
    fgets(str1, sizeof str1, stdin);
    
    // Remove newline character from fgets if present
    int len = calculatelength(str1);
    if (len > 0 && str1[len-1] == '\n') {
        str1[len-1] = '\0';
    }
    
    l = calculatelength(str1);
    printf("The length of the given string %s is: %d\n", str1, l);
    
    return 0;
}
int calculatelength(char* ch){
    int ctr = 0;
    while (*ch != '\0')
    {
        ctr++;
        ch++;
    }
    return ctr;
}