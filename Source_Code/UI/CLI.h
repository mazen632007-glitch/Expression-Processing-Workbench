#ifndef CLI_H
#define CLI_H

#include <iostream>
#include <string>
#include <cctype>
#include "LinkedList.h"
#include "BST.h"
#include "Queue.h"
#include "Evaluator.h"
using namespace std;

// Maximum number of records the system accepts (fixed arrays, as in Lab 3)
const int MAX_RECORDS = 100;

const string LINE = "========================================";

int toNumber(string text);
bool toSignedNumber(string text, int &value);
string removeSpaces(string text);
void printMenu();
void handleAdd();
void handleProcessNext();
void handleSearchBST(int id);
void handleUpdate(int id);
void handleDelete(int id);
void handleLinearSearch(int id);
void handleSortAndSearch();
void runMenu();

#endif
