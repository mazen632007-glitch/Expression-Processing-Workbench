#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

struct HistoryNode {
    int id;
    string infix;
    string postfix;
    int result;
    string status;
    HistoryNode *next;
};

extern HistoryNode *historyHead;

bool isHistoryEmpty();
int historySize();
HistoryNode* searchHistory(int id);
bool insertHistory(int id, string infix, string postfix, int result);
bool deleteHistory(int id);
void printRecord(HistoryNode *record);
void displayHistory();
void clearHistory();

void testLinkedList();

#endif
