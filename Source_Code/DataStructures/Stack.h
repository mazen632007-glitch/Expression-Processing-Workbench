#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

<<<<<<< HEAD

=======
>>>>>>> cca355a1a7b3006694953ea9bc77c1c24f4e5735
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
