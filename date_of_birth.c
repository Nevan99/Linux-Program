#include <stdio.h>

int main() {
    char name[100];
    char dob[20];
    int mobile;

    printf("Enter name, DOB, and mobile: ");
    scanf("%s %s %d", name, dob, &mobile);

    printf("Name    : %s\n", name);
    printf("DOB     : %s\n", dob);
    printf("Mobile  : %d\n", mobile);

    return 0;
}