#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

int evalStack[MAX];
int evalTop = -1;

void push(char c) {
    stack[++top] = c;
}

char pop() {
    return stack[top--];
}

char peek() {
    return stack[top];
}

void pushEval(int val) {
    evalStack[++evalTop] = val;
}

int popEval() {
    return evalStack[evalTop--];
}

int precedence(char op) {
    if (op == '+' || op == '-')
        return 1;
    if (op == '*' || op == '/')
        return 2;
    return 0;
}

void infixToPostfix(char infix[], char postfix[]) {
    int i, j = 0;
    char c;

    for (i = 0; infix[i] != '\0'; i++) {
        c = infix[i];

        if (isalnum(c)) { 
            postfix[j++] = c;
        } 
        else if (c == '(') {
            push(c);
        } 
        else if (c == ')') {
            while (top != -1 && peek() != '(')
                postfix[j++] = pop();
            pop();
        } 
        else { 
            while (top != -1 && precedence(peek()) >= precedence(c))
                postfix[j++] = pop();
            push(c);
        }
    }

    while (top != -1)
        postfix[j++] = pop();

    postfix[j] = '\0';
}

int evaluatePostfix(char postfix[]) {
    int i;
    char c;

    for (i = 0; postfix[i] != '\0'; i++) {
        c = postfix[i];

        if (isdigit(c)) {
            pushEval(c - '0'); 
        } 
        else {
            int val2 = popEval();
            int val1 = popEval();
            switch (c) {
                case '+': pushEval(val1 + val2); break;
                case '-': pushEval(val1 - val2); break;
                case '*': pushEval(val1 * val2); break;
                case '/': pushEval(val1 / val2); break;
            }
        }
    }

    return popEval();
}

int main() {
    char infix[MAX], postfix[MAX];

    printf("Enter infix expression (operands single digit): ");
    scanf("%s", infix);

    infixToPostfix(infix, postfix);
    printf("Postfix Expression: %s\n", postfix);

    int result = evaluatePostfix(postfix);
    printf("Evaluation Result: %d\n", result);

    return 0;
}
