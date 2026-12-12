#include "LinkedList.h"

HistoryNode *historyHead = NULL;
int historyCount = 0;

bool isHistoryEmpty() {
    return historyHead == NULL;
}

int historySize() {
    return historyCount;
}

HistoryNode* searchHistory(int id) {
    HistoryNode *temp = historyHead;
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

    HistoryNode *newNode = new HistoryNode;
    newNode->id = id;
    newNode->infix = infix;
    newNode->postfix = postfix;
    newNode->result = result;
    newNode->status = "Pending";
    newNode->next = NULL;

    if (historyHead == NULL)
        historyHead = newNode;
    else {
        HistoryNode *temp = historyHead;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    historyCount++;
    return true;
}

bool deleteHistory(int id) {
    HistoryNode *temp = historyHead;
    HistoryNode *prev = NULL;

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

void printRecord(HistoryNode *record) {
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
    HistoryNode *temp = historyHead;
    while (temp != NULL) {
        printRecord(temp);
        temp = temp->next;
    }
}

void clearHistory() {
    while (historyHead != NULL) {
        HistoryNode *temp = historyHead;
        historyHead = historyHead->next;
        delete temp;
    }
    historyCount = 0;
}
<<<<<<< HEAD


=======
// Runs this part on its own (see RUN in main.cpp)
>>>>>>> cca355a1a7b3006694953ea9bc77c1c24f4e5735
void testLinkedList() {
    cout << "--- Linked List test ---\n";
    insertHistory(1, "1+2", "", 0);
    insertHistory(2, "3*4", "", 0);
    insertHistory(3, "8-5", "", 0);
    displayHistory();
    cout << "Search ID 2: ";
    printRecord(searchHistory(2));
    deleteHistory(2);
    cout << "After deleting ID 2:\n";
    displayHistory();
    clearHistory();
    displayHistory();
}
