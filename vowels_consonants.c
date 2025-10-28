#include<stdio.h>


int main(){
    char str1[50];
    char *pt;
    int ctV,ctC;
    printf("\n\n Pointer : Count the number of vowels and consonants :\n"); 
    printf("----------------------------------------------------------\n");	
   
    printf("Input a string: ");
    // scanf("%c",&str1,stdin);
    fgets(str1,sizeof str1,stdin);
    pt = str1;
    ctV=ctC=0;
    while(*pt != '\0'){
        if((*pt >= 'A' && *pt <= 'Z') || (*pt >= 'a' && *pt <= 'z')){  // Check if alphabetic
            if(*pt == 'A'||*pt=='E'||*pt=='I'||*pt=='O'||*pt=='U'||*pt=='a'||*pt=='e'||*pt=='i'||*pt=='o'||*pt=='u'){
                ctV++;
            }else{
                ctC++;
            }
        }
        // Ignore non-alphabetic characters (spaces, newlines, etc.)
        pt++;
    }
    printf("Number of vowels and consonants are: %d,%d\n",ctV,ctC);
    return 0;
}