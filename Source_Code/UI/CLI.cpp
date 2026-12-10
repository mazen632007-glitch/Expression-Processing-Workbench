#include "CLI.h"

int currentId = 0;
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
bool toSignedNumber(string text, int &value) {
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
    } else {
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
    HistoryNode *p = findInIndex(id);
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
    HistoryNode *p = findInIndex(id);
    if (p != NULL)
        printRecord(p);
}

void handleUpdate(int id) {
    HistoryNode *p = findInIndex(id);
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
    HistoryNode *p = searchHistory(id);
    if (p == NULL)
        cout << "ID not found\n";
    else
        printRecord(p);
}

// Insertion sort of the evaluated results, then binary search on the sorted array
void handleSortAndSearch() {
    int count = 0;
    for (HistoryNode *t = historyHead; t != NULL; t = t->next)
        if (t->status == "Done")
            count++;

    if (count == 0) {
        cout << "No evaluated expressions yet\n";
        return;
    }

    int ids[MAX_RECORDS];
    int results[MAX_RECORDS];
    int k = 0;
    for (HistoryNode *t = historyHead; t != NULL; t = t->next) {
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
    } else {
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
