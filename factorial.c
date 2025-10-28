#include<stdio.h>

int factorial(int n){
    if(n == 0 || n == 1){
        return 1;  // Base case: 0! = 1 and 1! = 1
    }
    else if(n > 1){
        return n * factorial(n-1);  // Recursive case
    }
    else{
        return -1;  // Error case for negative numbers
    }
}

int main(){
    int n, factor;
    printf("Enter the n number for factorial: ");
    scanf("%d",&n);
    printf("\n");
    factor = factorial(n);
    printf("Factorial of %d is %d\n", n, factor);
    
}