#include <stdio.h> 

double square_root(double x) {
    double y=x/2, next_y = 0, epsilon=0.001;
    if (x==0){
        return 0;
    }//为什么0的情况如果没有这个if就停不下来？
    while (1){
        next_y = (y+(x/y))/2;
        if(next_y-y<epsilon && next_y-y>-epsilon){
            break;
        }
        y = next_y;
    }
    x = next_y;
    return x;
}


int main() {
    double x;
    scanf("%lf", &x);
    printf("%.3f\n", square_root(x));
    return 0;
}