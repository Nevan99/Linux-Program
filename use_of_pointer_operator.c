#include<stdio.h>

int main(){

    int m = 300;
    float fx = 300.600006;
    char cht = 'z';
    int *pt1 = &m;
    float *pt2 = &fx;
    char *pt3 = &cht;
    printf("\n\nPointer  :  Demonstrate the use of & and * operator  :\n");
    printf("----------------------------------------------------------\n");

    printf("Using & operator :\n");
    printf("--------------------\n");
    printf("address of m = %p\n", &m);
    printf("address of fx = %p\n", &fx);
    printf("address of cht = %p\n", &cht);
    printf("Using & and %% operator\n");
    printf("-------------------------\n");
    printf("value at address of m = %d\n",m);
    printf("value at address of fx = %f\n",fx);
    printf("value at address of cht = %c\n",cht);


}