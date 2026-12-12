#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <string>
#include <cctype>
using namespace std;


const int STACK_SIZE = 100;

bool isOpEmpty();
bool isOpFull();
int opSize();
void pushOp(char value);
void popOp();
char topOp();
void clearOpStack();
bool isNumEmpty();
bool isNumFull();
int numSize();
void pushNum(int value);
void popNum();
int topNum();
void clearNumStack();

void testStack();

#endif
