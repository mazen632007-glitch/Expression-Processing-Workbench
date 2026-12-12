#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

const int n = 100;

bool isQueueEmpty();
bool isQueueFull();
int queueSize();
void enqueueID(int id);
int frontID();
int dequeueID();
void removeFromQueue(int id);
void displayQueue();

void testQueue();

#endif
