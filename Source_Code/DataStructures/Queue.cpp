#include "Queue.h"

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

// Runs this part on its own (see RUN in main.cpp)
void testQueue() {
    cout << "--- Queue test (FIFO) ---\n";
    enqueueID(10);
    enqueueID(20);
    enqueueID(30);
    displayQueue();
    cout << "Front: " << frontID() << " | Size: " << queueSize() << endl;
    cout << "Dequeue: " << dequeueID() << endl;
    displayQueue();
    removeFromQueue(30);
    cout << "After removing 30: ";
    displayQueue();
    while (!isQueueEmpty())
        dequeueID();
    displayQueue();
}
