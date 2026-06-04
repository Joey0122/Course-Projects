#include <stdio.h>
int main(){
    int a,b,c;
    char operator;
    // printf("[In]: ");
    scanf("%d %c %d",&a,&operator,&b);
    switch (operator){
        case '+':
            c = a+b;
            break;
        case '-':
            c = a-b;
            break;
        case '*':
            c = a*b;
            break;
        case '/':
            c = a/b;
            break;
        default:
            printf("wrong");
            break;
    }
    // printf("[Out]: %d %c %d = %d",a,operator,b,c);
    printf("%d %c %d = %d",a,operator,b,c);
    return 0;
}