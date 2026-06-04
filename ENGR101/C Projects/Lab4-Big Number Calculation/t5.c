#include <stdio.h>
//#include <math.h>//You only need this for the formula method, and never submit it on JOJ

int factorial_iterative(int n) {
    int a = n;
    if (n==0){
        n = 1;
    }
    while(a>1){
        a -= 1;
        n = n*a;
    }
    return n;
}


int factorial_recursive(int n) {
    if (n==0){
        return 1;
    }
    else{
        return n*factorial_recursive(n-1);
    }
}


// int factorial_formula(int n) {
//     double a;
//     a = sqrt(2*M_PI*n)*pow(n/M_E,n);
//     return a;
// }
//防止编译出错


int factorial(int n) {
    // Use comment to select the method you want to test
    //return factorial_iterative(n);
    return factorial_recursive(n);
    //return factorial_formula(n);
}


int main() {
    int n;
    scanf("%d", &n);
    printf("%d\n", factorial(n));
    return 0;
}