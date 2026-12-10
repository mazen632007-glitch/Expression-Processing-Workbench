#ifndef EVALUATOR_H
#define EVALUATOR_H

#include <iostream>
#include <string>
#include <cctype>
#include "Stack.h"
using namespace std;

int precedence(char op);
bool isValidInfix(string infix);
string infixToPostfix(string infix, bool showSteps);
bool evaluatePostfix(string postfix, int &result);

void testEvaluator();

#endif
