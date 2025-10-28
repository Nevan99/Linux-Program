#include<stdio.h>

int main(){
    int m = 29;
    int *ab = &m;

    printf("Now ab is assigned with the address of m.\n");
    printf("Address of pointer ab: %p\n",(void*)ab);
    printf("Content of pointer ab: %d\n", *ab);
    *ab = 34;
    printf("Now the value of m assigned to 34 now.\n");
    printf("Address of pointer ab: %p\n",(void*)ab);
    printf("Content of pointer ab: %d\n",*ab);
    *ab = 7;
    printf("The pointer variable ab is assigned with the value 7 now.\n");
    printf("Address of m: %p\n",&m);
    printf("Value of m: %d\n",m);
    return 0;
}