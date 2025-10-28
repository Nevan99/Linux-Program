#include<stdio.h>
#include<stdlib.h>

// void swap_ref(*ele);

int main(){
    int n;
    float *ele;
    printf("Input the number of elements: ");
    scanf("%d",&n);
    ele = (float*)calloc(n,sizeof(float));
    if(ele == NULL){
        printf("No memory allocate!");
        exit(0);
    }
    for (int i=0; i<n; ++i){
        printf("element %d: ",i+1);
        scanf("%f",ele + i);
    }
    for (int i= 0; i<(n/2); i++){
        float temp = *(ele + i);
        *(ele + i) = *(ele + n - 1 - i);
        *(ele + n - 1 - i) = temp;  
    }
    for (int i=0; i < n; i++){
        printf("element %d: %.2f\n", i+1, *(ele + i));
    }
    return 0;
}