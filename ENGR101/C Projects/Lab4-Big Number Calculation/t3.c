#include <stdio.h>
#include "my_string.h"
// You are not allowed to include any other libraries


void sub(char A[], char B[], char result[]) {
    formatInput(A, B);
    // Your code starts here (solution about 30 lines)
    int lenA = strLen(A);
    int lenB = strLen(B);
    int maxLen = lenA > lenB ? lenA : lenB;
    int borrow = 0; 
    int cmp = compare(A,B);
    int i, a, b, diff;
    reverse(A);
    reverse(B);
    if (cmp==0){
        result[0]='0';
        result[1]='\0';
    }
    if (cmp==1){
        for(i=0;i<maxLen;i++){
            if (A[i] == '.') {
                result[i] = '.';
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
            diff = a-b-borrow;
            if (diff < 0) {
                diff += 10;
                borrow = 1;
            } else {
                borrow = 0;
            }
            result[i] = diff + '0';
        }
        reverse(result);
    }
    if(cmp==-1){
        for(i=0;i<maxLen;i++){
            if (B[i] == '.') {
                result[i] = '.';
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
            diff = b-a-borrow;
            if (diff < 0) {
                diff += 10;
                borrow = 1;
            } else {
                borrow = 0;
            }
            // printf("%s\n",result);
            result[i] = diff + '0';
        }
        reverse(result);
        int lenR=strLen(result);
        for (int j=lenR;j>0;j--){
            result[j]=result[j-1];
        }
        result[0]='-';
    }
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
        sub(A, B, result);
        printf("%s\n", result);
    }
    return 0;
}