#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
// #include <ctype.h>

#define MAX_VARIABLES 100
#define MAX_EXPR_LEN 256
#define MAX_TOKEN_LEN 64
#define MAX_STACK_SIZE 100
#define MAX_EXPRESSION_SIZE 256

// 检查字符是否为数字
int isDigit(char c) {
    return c >= '0' && c <= '9';
}

// 检查字符是否为字母
int isAlpha(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

// 检查字符是否为字母或数字
int isAlnum(char c) {
    return isAlpha(c) || isDigit(c);
}

// 检查字符是否为空白字符
int isSpace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f';
}


typedef struct {
    char data[MAX_STACK_SIZE];
    int top;
} CharStack;

typedef struct {
    char name[MAX_TOKEN_LEN];
    double value;
} Variable;

Variable variables[MAX_VARIABLES];
int variableCount = 0;

// 初始化栈
void initCharStack(CharStack* stack) {
    stack->top = -1;
}

// 判断栈是否为空
int isCharStackEmpty(CharStack* stack) {
    return stack->top == -1;
}

// 判断栈是否已满
int isCharStackFull(CharStack* stack) {
    return stack->top == MAX_STACK_SIZE - 1;
}

// 入栈操作
void pushChar(CharStack* stack, char value) {
    if (isCharStackFull(stack)) {
        printf("Error: Stack overflow\n");
        exit(EXIT_FAILURE);
    }
    stack->data[++stack->top] = value;
}

// 出栈操作
char popChar(CharStack* stack) {
    if (isCharStackEmpty(stack)) {
        printf("Error: Stack underflow\n");
        exit(EXIT_FAILURE);
    }
    return stack->data[stack->top--];
}

// 获取栈顶元素
char peekChar(CharStack* stack) {
    if (isCharStackEmpty(stack)) {
        return '\0';
    }
    return stack->data[stack->top];
}

typedef struct {
    double data[MAX_STACK_SIZE];
    int top;
} Stack;

// 初始化栈
void initStack(Stack* stack) {
    stack->top = -1;
}

// 判断栈是否为空
int isEmpty(Stack* stack) {
    return stack->top == -1;
}

// 判断栈是否已满
int isFull(Stack* stack) {
    return stack->top == MAX_STACK_SIZE - 1;
}

// 入栈操作
void push(Stack* stack, double value) {
    if (isFull(stack)) {
        printf("Error: Stack overflow\n");
        exit(EXIT_FAILURE);
    }
    stack->data[++stack->top] = value;
}

// 出栈操作
double pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Error: Stack underflow\n");
        exit(EXIT_FAILURE);
    }
    return stack->data[stack->top--];
}

// 检查是否是操作符
int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

// 操作符优先级
int precedence(char op) {
    switch (op) {
        case '+': case '-': return 1;
        case '*': case '/': return 2;
        case '^': return 3;
        default: return 0;
    }
}

// 判断是否是数字字符或小数点
int isNumberChar(char c) {
    return isDigit(c) || c == '.';
}

double calculate(double a, double b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': 
            if (b == 0) {
                printf("Error: Division by zero\n");
                exit(EXIT_FAILURE);
            }
            return a / b;
        case '^': return pow(a, b);
        default:
            printf("Error: Unknown operator %c\n", op);
            exit(EXIT_FAILURE);
    }
}

// 清除原有空格
void remove_spaces(char *str) {
    if (str == NULL) {
        return; // 如果输入为空指针，直接返回
    }

    char *src = str;  // 源指针，用于遍历原始字符串
    char *dst = str;  // 目标指针，用于写入非空格字符

    while (*src) {
        if (*src != ' ') {
            *dst = *src;  // 如果不是空格，则将字符复制到目标位置
            dst++;        // 目标指针向后移动
        }
        src++;  // 源指针向后移动
    }

    *dst = '\0';  // 在目标字符串的末尾添加字符串结束符
}

// 中缀转后缀函数
void infixToPostfix(char* infix, char* postfix) {
    CharStack stack;
    initCharStack(&stack);

    int i = 0, j = 0;
    while (infix[i] != '\0') {
        if (isSpace(infix[i]) || infix[i]==';') {
            // 跳过空格
            i++;
            continue;
        }

        if (isNumberChar(infix[i]) || (infix[i] == '-' && (i == 0 || infix[i-1] == '('))) {
            // 处理数字或负号开头的数字
            if (infix[i] == '-' && (i == 0 || infix[i-1] == '(')) {
                postfix[j++] = infix[i++];
            }
            while (isNumberChar(infix[i])) {
                postfix[j++] = infix[i++];
            }
            postfix[j++] = ' '; // 数字后加一个空格分隔
        } else if (isAlpha(infix[i])) {
            // 处理变量名
            while (isAlnum(infix[i])) {
                postfix[j++] = infix[i++];
            }
            postfix[j++] = ' '; // 变量名后加一个空格分隔
        } else if (infix[i] == '(') {
            // 左括号直接入栈
            pushChar(&stack, infix[i++]);
        } else if (infix[i] == ')') {
            // 右括号，弹出直到遇到左括号
            while (!isCharStackEmpty(&stack) && peekChar(&stack) != '(') {
                postfix[j++] = popChar(&stack);
                postfix[j++] = ' ';
            }
            if (isCharStackEmpty(&stack)) {
                printf("Error: Mismatched parentheses\n");
                exit(EXIT_FAILURE);
            }
            popChar(&stack); // 弹出左括号
            i++;
        } else if (isOperator(infix[i])) {
            // 操作符，按优先级弹出并入后缀表达式
            while (!isCharStackEmpty(&stack) &&
                   precedence(peekChar(&stack)) >= precedence(infix[i])) {
                postfix[j++] = popChar(&stack);
                postfix[j++] = ' ';
            }
            pushChar(&stack, infix[i++]);
        } else {
            printf("Error: Invalid character '%c'\n", infix[i]);
            exit(EXIT_FAILURE);
        }
    }

    // 弹出栈中剩余的操作符
    while (!isCharStackEmpty(&stack)) {
        if (peekChar(&stack) == '(' || peekChar(&stack) == ')') {
            printf("Error: Mismatched parentheses\n");
            exit(EXIT_FAILURE);
        }
        postfix[j++] = popChar(&stack);
        postfix[j++] = ' ';
    }

    postfix[j - 1] = '\0'; // 移除最后一个多余的空格
}

double getVariableValue(const char* varName) {
    for (int i = 0; i < variableCount; i++) {
        if (strcmp(variables[i].name, varName) == 0) {
            return variables[i].value;
        }
    }
    printf("Error: Undefined variable %s\n", varName);
    exit(EXIT_FAILURE);
}

double evaluateRPN(char* expression) {
    Stack stack;
    initStack(&stack);

    char* token = strtok(expression, " ");
    while (token != NULL) {
        if (isDigit(token[0]) || (token[0] == '-' && isDigit(token[1]))) {
            // 如果是数字，转换为 double 并入栈
            push(&stack, atof(token));
        } else if (isAlpha(token[0])) {
            // 如果是变量名，从变量表中查找其值并入栈
            double value = getVariableValue(token);
            push(&stack, value);
        } else if (isOperator(token[0]) && strlen(token) == 1) {
            // 如果是操作符，弹出两个操作数并计算结果
            double b = pop(&stack);
            double a = pop(&stack);
            push(&stack, calculate(a, b, token[0]));
        } else {
            printf("Error: Invalid token %s\n", token);
            exit(EXIT_FAILURE);
        }
        token = strtok(NULL, " ");
    }

    // 最终栈中应只剩下一个结果
    if (stack.top != 0) {
        printf("Error: Invalid RPN expression\n");
        exit(EXIT_FAILURE);
    }
    return pop(&stack);
}

int isValidVariableName(const char* varName) {
    if (varName == NULL || !isAlpha(varName[0])) {
        return 0; // 变量名为空或不以字母开头
    }
    for (int i = 1; varName[i] != '\0'; i++) {
        if (!isAlnum(varName[i]) && varName[i] != '_') {
            return 0; // 变量名包含非字母、数字或下划线的字符
        }
    }
    return 1; // 变量名有效
}

void setVariable(const char* varName, double value) {
    for (int i = 0; i < variableCount; i++) {
        if (strcmp(variables[i].name, varName) == 0) {
            variables[i].value = value; // 更新已有变量的值
            return;
        }
    }
    if (variableCount < MAX_VARIABLES) {
        strncpy(variables[variableCount].name, varName, MAX_TOKEN_LEN);
        variables[variableCount].value = value;
        variableCount++;
    } else {
        printf("Error: Variable table is full\n");
        exit(EXIT_FAILURE);
    }
}

void processLine(char* line) {
    char* equals = strchr(line, '=');
    char* semicolon = strchr(line, ';');
    int printResult = (semicolon == NULL);

    *equals = '\0';
    char* varName = line;
    char* expr = equals + 1;
    while (isSpace(*expr)) expr++;
    while (isSpace(varName[strlen(varName) - 1])) varName[strlen(varName) - 1] = '\0';

    
    if (!isValidVariableName(varName)) {
        printf("Error: Invalid variable name '%s'\n", varName);
        exit(EXIT_FAILURE);
    }

    char postfix[MAX_EXPR_LEN];
    infixToPostfix(expr, postfix);
    double value = evaluateRPN(postfix);
    
    setVariable(varName, value);

    if (printResult) {
        printf("%f\n", value);
    }
}

int main() {
    FILE* file = fopen("commands.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }
    char line[MAX_EXPR_LEN] = "";
    char postfix[MAX_EXPRESSION_SIZE];
    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        remove_spaces(line);
        char* found = strchr(line, '=');
        if (found != NULL) {
            processLine(line);
        } else {
            infixToPostfix(line, postfix);
            double result = evaluateRPN(postfix);
            printf("%f\n", result);
        }
    }

    fclose(file);
    return EXIT_SUCCESS;
}

