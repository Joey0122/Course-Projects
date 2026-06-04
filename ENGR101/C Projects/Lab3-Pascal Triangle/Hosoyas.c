#include <stdio.h>
static int fibonacci(int n){
    int a=0, b=1, f;
    if (n == 0||n ==1){
        return 1;
    }
    else{
        for(int i=2; i<=n; i++){
            f = a+b;
            a = b;
            b = f;
        }
        return f;
    }
    
}
//上面是输出第n个斐波那契数的函数
int main(){
    int n = 0, numberij = 0;
    char *spaces;
    char *format;
    //printf("");
    scanf("%d", &n);
    if(n<=6){
        spaces = " ";
        format = "%-2d";
    }
    else if(n<=10){
        spaces = "  ";
        format = "%-4d";
    }
    else if(n<=15){
        spaces = "   ";
        format = "%-6d";
    }
    else if(n<=19){
        spaces = "    ";
        format = "%-8d";
    }
    else if(n<=24){
        spaces = "     ";
        format = "%-10d";
    }
    else if(n<=29){
        spaces = "      ";
        format = "%-12d";
    }
    else if(n<=34){
        spaces = "       ";
        format = "%-14d";
    }
    else if(n<=39){
        spaces = "        ";
        format = "%-16d";
    }
    else{
        spaces = "         ";
        format = "%-18d";
    }
    for (int i=1; i<=n; i++){//row(the m in pdf)
        for (int k=1; k<=n-i; k++){//第i行前有n-i次空格,k只是循环计数
            printf("%s",spaces);
        }
        for (int j=1; j<=i; j++){//col(the n in pdf)
            numberij = fibonacci(i-j+1)*fibonacci(j);
            printf(format,numberij);
        }
        printf("\n");
    }
    return 0;
}