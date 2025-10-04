/* ROINITA Valentin - 314CB */
#include <stdlib.h>
#include <string.h>
#include "queue.h"

QNode* create_qnode(char* data) {
    QNode* new_node = (QNode*)malloc(sizeof(QNode));
    new_node->data = strdup(data);
    new_node->next = NULL;
    new_node->prev = NULL;
    return new_node;
}

Queue* create_queue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->front = NULL;
    queue->rear = NULL;
    return queue;
}

void enqueue(Queue* queue, char* data) {
    QNode* new_node = create_qnode(data);
    if(queue->rear == NULL) {
        queue->front = new_node;
        queue->rear = new_node;
    } else {
        queue->rear->next = new_node;
        new_node->prev = queue->rear;
        queue->rear = new_node;
    }
}

char* dequeue(Queue* queue) {
    if(queue->front == NULL) {
        return NULL;
    } else {
        QNode* temp = queue->front;
        char* data = strdup(temp->data);
        queue->front = queue->front->next;
        if(queue->front != NULL) {
            queue->front->prev = NULL;
        } else {
            queue->rear = NULL;
        }
        free(temp->data);
        free(temp);
        return data;
    }
}

void free_queue(Queue* queue) {
    QNode* temp = queue->front;
    QNode* next_node;
    while(temp != NULL) {
        next_node = temp->next;
        free(temp->data);
        free(temp);
        temp = next_node;
    }
    free(queue);
}

void reverse_queue(Queue* queue) {
    QNode* temp = queue->front;
    queue->front = queue->rear;
    queue->rear = temp;

    QNode* ptr = queue->front;
    while(ptr != NULL) {
        temp = ptr->next;
        ptr->next = ptr->prev;
        ptr->prev = temp;
        ptr = ptr->next;
    }
}