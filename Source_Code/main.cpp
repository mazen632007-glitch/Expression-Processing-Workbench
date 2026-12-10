#include "CLI.h"
#include "Stack.h"

// Change this number to choose what to run:
// 0 = full project   1 = Stack   2 = Queue
// 3 = Linked List    4 = BST     5 = Evaluator
const int RUN = 0;

int main() {
    switch (RUN) {
        case 0: runMenu(); break;
        case 1: testStack(); break;
        case 2: testQueue(); break;
        case 3: testLinkedList(); break;
        case 4: testBST(); break;
        case 5: testEvaluator(); break;
        default: cout << "Wrong RUN number\n";
    }
    return 0;
}
