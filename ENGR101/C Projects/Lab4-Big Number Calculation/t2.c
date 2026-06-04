#include <stdio.h>
#include "my_string.h"
// You are not allowed to include any other libraries


void add(char A[], char B[], char result[]) {
    formatInput(A, B);
    // Your code starts here (solution about 20 lines)
    int lenA = strLen(A);
    int lenB = strLen(B);
    int maxLen = lenA > lenB ? lenA : lenB;
    int carry = 0; 
    int i, a, b;
    reverse(A);
    reverse(B);
    for (i=0;i<=maxLen;i++){
        if (A[i] == '.') {
        result[strLen(result)] = '.';
        continue;
        }
        if (i>=lenA){
            a = 0;
        }else{
            a = A[i] - '0';
        }
        if(i>=lenB){
            b = 0;
        }else{
            b = B[i] - '0';
        }
        if (a+b+carry<10){
            result[i]=a+b+carry + '0';
            carry = 0;
        }else{
            result[i]=a+b+carry-10 + '0';
            carry = 1;
        }
        // result[strLen(result)]='\0';
    }
    reverse(result);
    // Your code ends here
    formatOutput(result);
}


// You are not allowed to modify the main function
// But you should understand how the main function works
int main() {
    char A[100], B[100], result[100];
    while (1) {
        for (int i = 0; i < 100; i++) {
            result[i] = '\0';
        }
        scanf("%s", A);
        if (A[0] == '-') break;
        scanf("%s", B);
        add(A, B, result);
        printf("%s\n", result);
    }
    return 0;
}