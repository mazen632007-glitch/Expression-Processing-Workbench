#include "Evaluator.h"

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Single-digit operands, + - * / and ( ). Spaces are removed before this check.
bool isValidInfix(string infix) {
    if (infix.length() == 0 || infix.length() > STACK_SIZE)
        return false;

    bool needNumber = true;
    clearOpStack();

    for (int i = 0; i < (int)infix.length(); i++) {
        char c = infix[i];
        if (needNumber) {
            if (isdigit(c))
                needNumber = false;
            else if (c == '(')
                pushOp(c);
            else
                return false;
        } else {
            if (precedence(c) > 0)
                needNumber = true;
            else if (c == ')' && !isOpEmpty())
                popOp();
            else
                return false;
        }
    }
    return !needNumber && isOpEmpty();
}

// showSteps = true prints every push and pop
string infixToPostfix(string infix, bool showSteps) {
    string postfix = "";
    clearOpStack();

    for (int i = 0; i < (int)infix.length(); i++) {
        char c = infix[i];
        if (isdigit(c)) {
            postfix += c;
        }
        else if (c == '(') {
            pushOp(c);
            if (showSteps) cout << "push " << c << " | size " << opSize() << endl;
        }
        else if (c == ')') {
            while (!isOpEmpty() && topOp() != '(') {
                if (showSteps) cout << "pop " << topOp() << " | size " << opSize() - 1 << endl;
                postfix += topOp();
                popOp();
            }
            popOp(); // remove '('
            if (showSteps) cout << "pop ( | size " << opSize() << endl;
        }
        else { // operator
            while (!isOpEmpty() && precedence(topOp()) >= precedence(c)) {
                if (showSteps) cout << "pop " << topOp() << " | size " << opSize() - 1 << endl;
                postfix += topOp();
                popOp();
            }
            pushOp(c);
            if (showSteps) cout << "push " << c << " | size " << opSize() << endl;
        }
    }

    while (!isOpEmpty()) {
        if (showSteps) cout << "pop " << topOp() << " | size " << opSize() - 1 << endl;
        postfix += topOp();
        popOp();
    }
    return postfix;
}

// Returns false on division by zero or a result too large for int
bool evaluatePostfix(string postfix, int &result) {
    clearNumStack();

    for (int i = 0; i < (int)postfix.length(); i++) {
        char c = postfix[i];
        if (isdigit(c)) {
            pushNum(c - '0'); // convert char to int
        } else {
            long long b = topNum(); popNum();
            long long a = topNum(); popNum();
            long long value = 0;

            if (c == '/' && b == 0)
                return false;

            switch (c) {
                case '+': value = a + b; break;
                case '-': value = a - b; break;
                case '*': value = a * b; break;
                case '/': value = a / b; break;
            }

            if (value > 2147483647 || value < -2147483647)
                return false;
            pushNum((int)value);
        }
    }
    result = topNum();
    return true;
}

// Runs this part on its own (see RUN in main.cpp)
void testEvaluator() {
    cout << "--- Evaluator test ---\n";
    string infix = "(2+3)*4";
    if (!isValidInfix(infix)) {
        cout << "Invalid expression\n";
        return;
    }
    string postfix = infixToPostfix(infix, true);
    int result = 0;
    cout << "Infix: " << infix << " | Postfix: " << postfix;
    if (evaluatePostfix(postfix, result))
        cout << " | Result: " << result << endl;
}
