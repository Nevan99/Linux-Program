#include<stdio.h>

int main(){
    int arr[]={5,7,2,9,8};
    int *ptr = arr;
    for (int i = 0; i<5; i++){
        printf("%d\n",*(ptr+i));

    }
    return 0;

}