/* ROINITA Valentin - 314CB */
#ifndef QUEUE_H
#define QUEUE_H

#include <stdlib.h>

// Define the QNode structure
typedef struct QNode {
    char* data;
    struct QNode* next;
    struct QNode* prev;
} QNode;

// Define the Queue structure
typedef struct Queue {
    QNode* front;
    QNode* rear;
} Queue;

// Function declarations
QNode* create_qnode(char* data);
Queue* create_queue();
void enqueue(Queue* queue, char* data);
char* dequeue(Queue* queue);
void free_queue(Queue* queue);
void reverse_queue(Queue* queue);

#endif // QUEUE_H