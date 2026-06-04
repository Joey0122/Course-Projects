#include <stdio.h>
#include "my_string.h"
//You are not allowed to include any other libraries


int strLen(char A[]) {
    int len = 0;
    while (A[len]!='\0'){
        len++;
    }
    return len; 
}


int findPoint(char A[]) {
    int point = 0;
    while(A[point]!='\0'){
        if(A[point]=='.'){
            return point;
        }
        point++;
    }
    return -1; 
}


void formatInput(char A[], char B[]) {
    int LenA=strLen(A);
    int LenB=strLen(B);
    if (findPoint(A)==-1){
        A[LenA]='.';
        A[LenA+1]='0';
        A[LenA+2]='\0';
    }
    if (findPoint(B)==-1){
        B[LenB]='.';
        B[LenB+1]='0';
        B[LenB+2]='\0';
    }
    int a=strLen(A)-findPoint(A)-1,b=strLen(B)-findPoint(B)-1;//计算小数位数
    if(a>b){
        for(int i=b;i<a;i++){
            LenB=strLen(B);
            B[LenB]='0';
            B[LenB+1]='\0';
        }
    }
    else{
        for(int i=a;i<b;i++){
            LenA=strLen(A);
            A[LenA]='0';
            A[LenA+1]='\0';
        }
    }
    return; 
}


void formatOutput(char result[]) {
    int j=findPoint(result),l=strLen(result);
    if (result[0]=='0'&&result[1]=='\0'){
        return;
    }
    //去掉后面的0
    for (int i = l - 1; i > j; i--) {
    if (result[i] != '0') {
        break;
    } else {
        result[i] = '\0';
    }
    }

    //去掉前面的0
    //对于负数
    int k = 0;
    if (result[0]=='-'){
        for(;;){
            if (result[1]!='0'){
                break;
            }
            else if(result[2]=='.'){
                break;
            }
            else{
                for(int p=1;p<l;p++){
                    result[p]=result[p+1];
                }
            }
        }
    }
    //对于正数
    else {
        while (k < j-1 && result[k] == '0') {
            k++;
        }
        if (k > 0) {
            for (int i=0;i<l-k;i++){
                result[i] = result[i + k];
            }
            result[l-k] = '\0';
        }
    }
    //去掉如果在最后的小数点
    if (findPoint(result)==strLen(result)-1){
        result[findPoint(result)]='\0';
    }
    //补如果在第一个的小数点
    if(findPoint(result)==0){
        for (int p = strLen(result);p>0;p--){
            result[p]=result[p-1];
        }
        result[0]='0';
    }
    return; 
}


/**
 * @brief Compare two numbers
 * 
 * @param A The first number
 * @param B The second number
 * 
 * @return -1 if A < B, 0 if A == B, 1 if A > B
 * 
 * @note All the input would has the same decimal length (after formatInput)
 * 
 * @example
 * char A[] = "123.000";
 * char B[] = "123.456";
 * int cmp = compare(A, B);  // cmp will be -1
 * 
 * char A[] = "123.456";
 * char B[] = "123.456";
 * int cmp = compare(A, B);  // cmp will be 0
 * 
 * char A[] = "123.456";
 * char B[] = "123.000";
 * int cmp = compare(A, B);  // cmp will be 1
 */
int compare(char A[], char B[]) {
    int i = 0;
    int lenA = strLen(A);
    int lenB = strLen(B);
    int pointA = findPoint(A);
    int pointB = findPoint(B);
    // 比较整数部分
    while (i < pointA && i < pointB) {
        if (pointA==pointB){
            if (A[i] < B[i]) {
            return -1;
            } 
            else if (A[i] > B[i]) {
                return 1;
            }
        }
        else if(pointA<pointB){
            return -1;
        }
        else {
            return 1;
        }
        i++;
    }
    // 比较小数部分
    i = pointA + 1;
    while (i < lenA && i < lenB) {
        if (A[i] < B[i]) {
            return -1;
        } else if (A[i] > B[i]) {
            return 1;
        }
        i++;
    }
    // 所有位都相同返回0
    return 0;;
}


/**
 * @brief Reverse a char array
 * 
 * @param A The input char array
 * 
 * @example
 * char A[] = "123";
 * reverse(A);  // A will be "321"
 * 
 * char B[] = "1234";
 * reverse(B);  // B will be "4321"
 */
// void reverse(char A[]) {
//     char temp[100];
//     for (int i=0; i<strLen(A);i++){
//         temp[i]=A[strLen(A)-i-1];
//     }
//     int end=strLen(temp);
//     temp[end]='\0';
//     for (int j=0; j<end;j++){//要把最后的'\0'拿上
//         A[j]=temp[j];
//     }//事后通过AI发现可以逐个字符替换
//     return;
// }


void reverse(char A[]) {
    int len = strLen(A);
    char temp[100];

    // 反转字符串并存储在 temp 中
    for (int i = 0; i < len; i++) {
        temp[i] = A[len - i - 1];
    }
    temp[len] = '\0';  // 确保 temp 的最后一个字符是 '\0'

    // 将 temp 复制回 A
    for (int j = 0; j <= len; j++) {
        A[j] = temp[j];
    }
}