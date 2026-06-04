#include <stdio.h>
int main()
{
    int n;
    //printf("");
    scanf("%d", &n);
    int a=1, b=1, c=0;
    if (n==1){
        printf("1");
        return 0;
    }
    if(n==2){
        printf("1-1");
        return 0;
    }
    if(n>=3){
        printf("1-1");
        for (int i=3;i<=n; i++){
            c = a+b;
            printf("-%d",c);
            a=b;
            b=c;
        }
        return 0;
    }
}