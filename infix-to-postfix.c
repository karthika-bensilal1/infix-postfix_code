#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define SIZE 100

char stack[SIZE];
int top = -1;

int evalStack[SIZE];
int evalTop = -1;

void push(char c) {
    stack[++top] = c;
}

char pop() {
    return stack[top--];
}


void pushEval(int val) {
    evalStack[++evalTop] = val;
}
int popEval() {
    return evalStack[evalTop--];
}

int precedence(char op) {
    if(op == '+' || op == '-') return 1;
    if(op == '*' || op == '/') return 2;
    if(op == '^') return 3;
    return 0;
}
void infixToPostfix(char infix[], char postfix[]) {
    int i, k = 0;
    char ch;

    for(i = 0; infix[i] != '\0'; i++) {
        ch = infix[i];

        if(isalnum(ch)) {  // operand
            postfix[k++] = ch;
        }
        else if(ch == '(') {
            push(ch);
        }
        else if(ch == ')') {
            while(top != -1 && stack[top] != '(')
                postfix[k++] = pop();
            pop(); // remove '('
        }
        else { // operator
            while(top != -1 && precedence(stack[top]) >= precedence(ch))
                postfix[k++] = pop();
            push(ch);
        }
    }

    while(top != -1) {
        postfix[k++] = pop();
    }

    postfix[k] = '\0';
}

int evaluatePostfix(char postfix[]) {
    int i;
    char ch;
    int op1, op2;

    for(i = 0; postfix[i] != '\0'; i++) {
        ch = postfix[i];

        if(isdigit(ch)) {
            pushEval(ch - '0'); // convert char digit to int
        }
        else { // operator
            op2 = popEval();
            op1 = popEval();

            switch(ch) {
                case '+': pushEval(op1 + op2); break;
                case '-': pushEval(op1 - op2); break;
                case '*': pushEval(op1 * op2); break;
                case '/': pushEval(op1 / op2); break;
               // case '^': pushEval((int)pow(op1, op2)); break;
            }
        }
    }

    return popEval();
}

int main() {
    char infix[SIZE], postfix[SIZE];

    printf("Enter Infix Expression: ");
    scanf("%s", infix);

    infixToPostfix(infix, postfix);

    printf("Postfix Expression: %s\n", postfix);

    int hasDigit = 0;
    for(int i = 0; postfix[i] != '\0'; i++) {
        if(isdigit(postfix[i])) {
            hasDigit = 1;
            break;
        }
    }

    if(hasDigit) {
        int result = evaluatePostfix(postfix);
        printf("Evaluated Result: %d\n", result);
    }
    else {
        printf("\n");
    }

    return 0;
}
