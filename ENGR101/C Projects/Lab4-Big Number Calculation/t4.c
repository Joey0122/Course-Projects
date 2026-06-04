#include <stdio.h> 
// You are not allowed to include any other libraries


int multiply_iterative(int num1, int num2) {
    // You iteration times should be as small as possible
    int iteration,i,addnum;
    if (num1==0||num2==0){
        return 0;
    }
    else if (num1>num2){
        iteration = num2;
        addnum = num1;
        for (i=0;i<iteration-1;i++){
            num1 += addnum;
        }
        return num1;
    }
    else{
        iteration = num1;
        addnum = num2;
        for (i=0;i<iteration-1;i++){
            num2 += addnum;
        }
        return num2;
    }
    // return num1 + num2;
}


/**
 * @brief Calculate the product of two integers using a recursive approach
 * 
 * @param num1 The first positive integer
 * @param num2 The second positive integer
 * 
 * @return The product of num1 and num2
 * 
 * @example
 * int result = multiply_recursive(3, 4);  // result will be 12
 */
int multiply_recursive(int num1, int num2) {
    if(num1>1){
        return multiply_recursive(num1-1,num2+multiply_recursive(num1-1,num2));
    }
    else{
        return num2;
    }
}


/**
 * @brief Calculate the product of two integers using a digit operation approach
 * 
 * @param num1 The first positive integer
 * @param num2 The second positive integer
 * 
 * @return The product of num1 and num2
 * 
 * @example
 * int result = multiply_binary(3, 4);  // result will be 12
 */
int multiply_binary(int num1, int num2) {
    // Your code starts here
    // You should use bitwise operations
    
    return num1 + num2;
    // Your code ends here
}


int multiply(int num1, int num2) {
    // Use comment to select the method you want to test
    return multiply_iterative(num1, num2);
    //return multiply_recursive(num1, num2);
    //return multiply_binary(num1, num2);
}

int main() {
    int num1, num2;
    // printf("[In]: ");
    scanf("%d %d", &num1, &num2);
    // printf("[Out]: %d\n", multiply(num1, num2));
    printf("%d\n", multiply(num1, num2));
    return 0;
}
