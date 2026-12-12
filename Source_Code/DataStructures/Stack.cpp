#include "Stack.h"

<<<<<<< HEAD

=======
>>>>>>> cca355a1a7b3006694953ea9bc77c1c24f4e5735
char opStack[STACK_SIZE];
int opTop = -1;

bool isOpEmpty() {
    return opTop == -1;
}

bool isOpFull() {
    return opTop == STACK_SIZE - 1;
}

int opSize() {
    return opTop + 1;
}

void pushOp(char value) {
    if (isOpFull()) {
        cout << "Stack Overflow\n";
        return;
    }
    opTop++;
    opStack[opTop] = value;
}

void popOp() {
    if (isOpEmpty()) {
        cout << "Stack Underflow\n";
        return;
    }
    opTop--;
}

char topOp() {
    if (isOpEmpty()) {
        cout << "Stack is empty\n";
        return '\0';
    }
    return opStack[opTop];
}

void clearOpStack() {
    opTop = -1;
}

<<<<<<< HEAD

=======
>>>>>>> cca355a1a7b3006694953ea9bc77c1c24f4e5735
int numStack[STACK_SIZE];
int numTop = -1;

bool isNumEmpty() {
    return numTop == -1;
}

bool isNumFull() {
    return numTop == STACK_SIZE - 1;
}

int numSize() {
    return numTop + 1;
}

void pushNum(int value) {
    if (isNumFull()) {
        cout << "Stack Overflow\n";
        return;
    }
    numTop++;
    numStack[numTop] = value;
}

void popNum() {
    if (isNumEmpty()) {
        cout << "Stack Underflow\n";
        return;
    }
    numTop--;
}

int topNum() {
    if (isNumEmpty()) {
        cout << "Stack is empty\n";
        return -1;
    }
    return numStack[numTop];
}

void clearNumStack() {
    numTop = -1;
}
<<<<<<< HEAD


=======
// Runs this part on its own (see RUN in main.cpp)
>>>>>>> cca355a1a7b3006694953ea9bc77c1c24f4e5735
void testStack() {
    cout << "--- Stack test (LIFO) ---\n";
    clearOpStack();
    pushOp('+');
    pushOp('*');
    pushOp('-');
    cout << "Size: " << opSize() << endl;
    while (!isOpEmpty()) {
        cout << "Top: " << topOp() << " -> pop" << endl;
        popOp();
    }
    cout << "Size: " << opSize() << endl;
}
