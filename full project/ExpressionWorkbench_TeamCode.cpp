#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// ========== Linked List ==========
struct HistoryNode {
    int id;
    string infix;
    string postfix;
    int result;
    string status;
    HistoryNode* next;
};

HistoryNode* historyHead = NULL;
int historyCount = 0;

bool isHistoryEmpty() {
    return historyHead == NULL;
}

int historySize() {
    return historyCount;
}

HistoryNode* searchHistory(int id) {
    HistoryNode* temp = historyHead;
    while (temp != NULL) {
        if (temp->id == id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

bool insertHistory(int id, string infix, string postfix, int result) {
    if (searchHistory(id) != NULL) {
        cout << "ID already exists" << endl;
        return false;
    }

    HistoryNode* newNode = new HistoryNode;
    newNode->id = id;
    newNode->infix = infix;
    newNode->postfix = postfix;
    newNode->result = result;
    newNode->status = "Pending";
    newNode->next = NULL;

    if (historyHead == NULL)
        historyHead = newNode;
    else {
        HistoryNode* temp = historyHead;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    historyCount++;
    return true;
}

bool deleteHistory(int id) {
    HistoryNode* temp = historyHead;
    HistoryNode* prev = NULL;

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "ID not found" << endl;
        return false;
    }

    if (prev == NULL)
        historyHead = temp->next;
    else
        prev->next = temp->next;

    delete temp;
    historyCount--;
    return true;
}

void printRecord(HistoryNode* record) {
    cout << "ID " << record->id << " | " << record->infix << " | " << record->status;
    if (record->status == "Done")
        cout << " | Postfix: " << record->postfix << " | Result: " << record->result;
    cout << endl;
}

void displayHistory() {
    if (isHistoryEmpty()) {
        cout << "Empty history" << endl;
        return;
    }
    HistoryNode* temp = historyHead;
    while (temp != NULL) {
        printRecord(temp);
        temp = temp->next;
    }
}

void clearHistory() {
    while (historyHead != NULL) {
        HistoryNode* temp = historyHead;
        historyHead = historyHead->next;
        delete temp;
    }
    historyCount = 0;
}

// ========== BST ==========
struct TreeNode {
    int id;
    HistoryNode* record;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* treeRoot = NULL;

TreeNode* insertTree(TreeNode* root, HistoryNode* record) {
    if (root == NULL) {
        TreeNode* newNode = new TreeNode;
        newNode->id = record->id;
        newNode->record = record;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    if (record->id < root->id)
        root->left = insertTree(root->left, record);
    else if (record->id > root->id)
        root->right = insertTree(root->right, record);

    return root;
}

TreeNode* searchTree(TreeNode* root, int id) {
    if (root == NULL || root->id == id)
        return root;

    if (id < root->id)
        return searchTree(root->left, id);
    else
        return searchTree(root->right, id);
}

TreeNode* getSuccessor(TreeNode* curr) {
    curr = curr->right;
    while (curr != NULL && curr->left != NULL)
        curr = curr->left;
    return curr;
}

TreeNode* deleteTree(TreeNode* root, int id) {
    if (root == NULL)
        return root;

    if (id < root->id)
        root->left = deleteTree(root->left, id);
    else if (id > root->id)
        root->right = deleteTree(root->right, id);
    else {
        if (root->left == NULL) {
            TreeNode* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == NULL) {
            TreeNode* temp = root->left;
            delete root;
            return temp;
        }
        TreeNode* succ = getSuccessor(root);
        root->id = succ->id;
        root->record = succ->record;
        root->right = deleteTree(root->right, succ->id);
    }
    return root;
}

void inorderTree(TreeNode* root) {
    if (root == NULL)
        return;
    inorderTree(root->left);
    printRecord(root->record);
    inorderTree(root->right);
}

void preorderTree(TreeNode* root) {
    if (root == NULL)
        return;
    printRecord(root->record);
    preorderTree(root->left);
    preorderTree(root->right);
}

TreeNode* clearTree(TreeNode* root) {
    if (root == NULL)
        return NULL;
    clearTree(root->left);
    clearTree(root->right);
    delete root;
    return NULL;
}

bool isIndexEmpty() {
    return treeRoot == NULL;
}

bool containsID(int id) {
    return searchTree(treeRoot, id) != NULL;
}

void addToIndex(HistoryNode* record) {
    if (record == NULL || containsID(record->id)) {
        cout << "Invalid or duplicate ID" << endl;
        return;
    }
    treeRoot = insertTree(treeRoot, record);
}

void removeFromIndex(int id) {
    if (!containsID(id)) {
        cout << "ID not found" << endl;
        return;
    }
    treeRoot = deleteTree(treeRoot, id);
}

HistoryNode* findInIndex(int id) {
    TreeNode* found = searchTree(treeRoot, id);
    if (found == NULL) {
        cout << "ID not found" << endl;
        return NULL;
    }
    return found->record;
}

void showInorder() {
    if (isIndexEmpty())
        cout << "Empty index" << endl;
    else
        inorderTree(treeRoot);
}

void showPreorder() {
    if (isIndexEmpty())
        cout << "Empty index" << endl;
    else
        preorderTree(treeRoot);
}

// ========== Queue ==========
const int n = 100;
int queueArr[n];
int front = -1, rear = -1;

bool isQueueEmpty() {
    return front == -1;
}

bool isQueueFull() {
    return (rear + 1) % n == front;
}

int queueSize() {
    if (isQueueEmpty())
        return 0;
    return (rear - front + n) % n + 1;
}

void enqueueID(int id) {
    if (isQueueFull()) {
        cout << "Queue full\n";
        return;
    }
    if (front == -1)
        front = 0;
    rear = (rear + 1) % n;
    queueArr[rear] = id;
}

// Returns -1 if the queue is empty
int frontID() {
    if (isQueueEmpty())
        return -1;
    return queueArr[front];
}

int dequeueID() {
    if (isQueueEmpty()) {
        return -1;
    }
    int id = frontID();
    if (front == rear)
        front = rear = -1;
    else
        front = (front + 1) % n;
    return id;
}

// Rotate the whole queue and keep every ID except the deleted one
void removeFromQueue(int id) {
    int count = queueSize();
    for (int i = 0; i < count; i++) {
        int current = dequeueID();
        if (current != id)
            enqueueID(current);
    }
}

void displayQueue() {
    if (isQueueEmpty()) {
        cout << "Empty queue\n";
        return;
    }
    int i = front;
    while (i != rear) {
        cout << queueArr[i] << " ";
        i = (i + 1) % n;
    }
    cout << queueArr[rear] << endl;
}

// ========== Stack ==========
// Array stacks (Lab 2). One for operators (char), one for operands (int).
const int STACK_SIZE = 100;

// ----- operator stack -----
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

// ----- operand stack -----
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

// ========== Evaluator ==========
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
        }
        else {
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
bool evaluatePostfix(string postfix, int& result) {
    clearNumStack();

    for (int i = 0; i < (int)postfix.length(); i++) {
        char c = postfix[i];
        if (isdigit(c)) {
            pushNum(c - '0'); // convert char to int
        }
        else {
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

// ========== CLI ==========
// Maximum number of records the system accepts (fixed arrays, as in Lab 3)
const int MAX_RECORDS = 100;

int currentId = 0;
const string LINE = "========================================";

int toNumber(string text) {
    if (text.length() == 0 || text.length() > 9)
        return -1;

    int number = 0;
    for (int i = 0; i < (int)text.length(); i++) {
        if (!isdigit(text[i]))
            return -1;
        number = number * 10 + (text[i] - '0');
    }
    return number;
}

// Same as toNumber but accepts a leading '-' (results can be negative).
// Returns false when the text is not a valid integer.
bool toSignedNumber(string text, int& value) {
    if (text.length() == 0 || text.length() > 11)
        return false;

    int start = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        start = 1;
        if (text.length() == 1)
            return false;
    }

    long long number = 0; // long long so 10-digit results like 1937102445 fit
    for (int i = start; i < (int)text.length(); i++) {
        if (!isdigit(text[i]))
            return false;
        number = number * 10 + (text[i] - '0');
    }
    if (number > 2147483647)
        return false;
    value = negative ? -(int)number : (int)number;
    return true;
}

// Remove spaces and tabs so "3 + 4" is accepted like "3+4"
string removeSpaces(string text) {
    string clean = "";
    for (int i = 0; i < (int)text.length(); i++)
        if (text[i] != ' ' && text[i] != '\t' && text[i] != '\r')
            clean += text[i];
    return clean;
}

void printMenu() {
    cout << "\n" << LINE << endl;
    cout << "=== Expression Processing Workbench ===\n";
    cout << "Records: " << historySize() << " | Waiting: " << queueSize() << endl;
    cout << "1 Add expression       2 Process next       3 Search BST\n";
    cout << "4 Update expression    5 Delete expression  6 History\n";
    cout << "7 Queue                8 Inorder            9 Preorder\n";
    cout << "10 Linear search       11 Sort + binary search\n";
    cout << "0 Exit\n";
    cout << LINE << endl;
    cout << "Choice: ";
}

void handleAdd() {
    if (historySize() >= MAX_RECORDS) {
        cout << "History full (max " << MAX_RECORDS << " records)\n";
        return;
    }
    if (isQueueFull()) {
        cout << "Queue full\n";
        return;
    }

    string idText, infix;
    cout << "ID (press Enter for automatic): ";
    if (!getline(cin, idText))
        return;
    cout << "Infix (single-digit operands, spaces allowed): ";
    if (!getline(cin, infix))
        return;
    infix = removeSpaces(infix);

    if (!isValidInfix(infix)) {
        cout << "Invalid expression\n";
        return;
    }

    int newId;
    if (idText.length() == 0) {
        currentId++;
        while (containsID(currentId))
            currentId++;
        newId = currentId;
    }
    else {
        newId = toNumber(idText);
        if (newId <= 0) {
            cout << "Invalid ID\n";
            return;
        }
        if (containsID(newId)) {
            cout << "Duplicate ID\n";
            return;
        }
    }

    insertHistory(newId, infix, "", 0);
    addToIndex(searchHistory(newId));
    enqueueID(newId);
    cout << "Added (ID: " << newId << ")\n";
}

void handleProcessNext() {
    int id = frontID();
    if (id == -1) {
        cout << "Empty queue\n";
        return;
    }

    dequeueID();
    HistoryNode* p = findInIndex(id);
    if (p == NULL)
        return;

    cout << "Operator stack steps:\n";
    p->postfix = infixToPostfix(p->infix, true);

    if (evaluatePostfix(p->postfix, p->result))
        p->status = "Done";
    else {
        p->status = "Failed";
        cout << "Invalid calculation (division by zero or overflow)\n";
    }
    printRecord(p);
}

void handleSearchBST(int id) {
    HistoryNode* p = findInIndex(id);
    if (p != NULL)
        printRecord(p);
}

void handleUpdate(int id) {
    HistoryNode* p = findInIndex(id);
    if (p == NULL)
        return;

    if (p->status != "Pending" && isQueueFull()) {
        cout << "Queue full\n";
        return;
    }

    string infix;
    cout << "New infix (spaces allowed): ";
    if (!getline(cin, infix))
        return;
    infix = removeSpaces(infix);

    if (!isValidInfix(infix)) {
        cout << "Invalid expression\n";
        return;
    }

    if (p->status != "Pending")
        enqueueID(id);

    p->infix = infix;
    p->postfix = "";
    p->result = 0;
    p->status = "Pending";
    cout << "Updated\n";
}

void handleDelete(int id) {
    if (!containsID(id)) {
        cout << "ID not found\n";
        return;
    }

    removeFromIndex(id);
    removeFromQueue(id);
    deleteHistory(id);

    cout << "Deleted\n";
}

void handleLinearSearch(int id) {
    HistoryNode* p = searchHistory(id);
    if (p == NULL)
        cout << "ID not found\n";
    else
        printRecord(p);
}

// Insertion sort of the evaluated results, then binary search on the sorted array
void handleSortAndSearch() {
    int count = 0;
    for (HistoryNode* t = historyHead; t != NULL; t = t->next)
        if (t->status == "Done")
            count++;

    if (count == 0) {
        cout << "No evaluated expressions yet\n";
        return;
    }

    int ids[MAX_RECORDS];
    int results[MAX_RECORDS];
    int k = 0;
    for (HistoryNode* t = historyHead; t != NULL; t = t->next) {
        if (t->status == "Done") {
            ids[k] = t->id;
            results[k] = t->result;
            k++;
        }
    }

    // insertion sort (ascending by result), IDs move together with results
    for (int i = 1; i < count; i++) {
        int keyResult = results[i];
        int keyId = ids[i];
        int j = i - 1;
        while (j >= 0 && results[j] > keyResult) {
            results[j + 1] = results[j];
            ids[j + 1] = ids[j];
            j--;
        }
        results[j + 1] = keyResult;
        ids[j + 1] = keyId;
    }

    cout << "Sorted by result (insertion sort):\n";
    for (int i = 0; i < count; i++)
        cout << "ID " << ids[i] << " -> " << results[i] << endl;

    string input;
    int target;
    cout << "Result to search (binary search): ";
    if (!getline(cin, input) || !toSignedNumber(input, target)) {
        cout << "Invalid number\n";
        return;
    }

    int low = 0, high = count - 1, steps = 0, found = -1;
    while (low <= high) {
        int mid = (low + high) / 2;
        steps++;
        if (results[mid] == target) {
            found = mid;
            break;
        }
        if (results[mid] < target)
            low = mid + 1;
        else
            high = mid - 1;
    }

    if (found == -1) {
        cout << "No expression has this result (" << steps << " step(s))\n";
    }
    else {
        int first = found, last = found;
        while (first > 0 && results[first - 1] == target)
            first--;
        while (last < count - 1 && results[last + 1] == target)
            last++;
        cout << "Found after " << steps << " step(s):\n";
        for (int i = first; i <= last; i++)
            cout << "ID " << ids[i] << " -> " << results[i] << endl;
    }
}

// getline is used for all input so wrong input (letters, spaces, empty line)
// never breaks the menu the way cin >> would.
void runMenu() {
    string input;
    int choice, id = 0;

    do {
        printMenu();
        if (!getline(cin, input))
            break;
        choice = toNumber(input);
        cout << LINE << endl;

        if (choice == 3 || choice == 4 || choice == 5 || choice == 10) {
            cout << "ID: ";
            if (!getline(cin, input))
                break;
            id = toNumber(input);
            if (id == -1) {
                cout << "Invalid ID\n";
                continue;
            }
        }

        switch (choice) {
        case 0: break;
        case 1: handleAdd(); break;
        case 2: handleProcessNext(); break;
        case 3: handleSearchBST(id); break;
        case 4: handleUpdate(id); break;
        case 5: handleDelete(id); break;
        case 6: displayHistory(); break;
        case 7: displayQueue(); break;
        case 8: showInorder(); break;
        case 9: showPreorder(); break;
        case 10: handleLinearSearch(id); break;
        case 11: handleSortAndSearch(); break;
        default: cout << "Invalid choice\n";
        }
        cout << LINE << endl;
    } while (choice != 0);

    cout << "Goodbye\n";
    treeRoot = clearTree(treeRoot);
    clearHistory();
}

int main() {
    runMenu();
    return 0;
}
