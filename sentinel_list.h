/* ROINITA Valentin - 314CB */
#ifndef SENTINEL_LIST_H
#define SENTINEL_LIST_H

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    char data;
    struct Node* next;
    struct Node* prev;
} Node;

typedef struct SentinelList {
    FILE* fout;
    Node* sentinel;
    Node* current;
} SentinelList;

Node* create_node(char data);
SentinelList* create_list();
void add_node(SentinelList* list, char data);
void move_pointer_left(SentinelList* list);
void move_pointer_right(SentinelList* list);
void delete_node(SentinelList* list);
void insert_node_left(SentinelList* list, char data);
void insert_node_right(SentinelList* list, char data);
void delete_all_nodes(SentinelList* list);
Node* get_current_node(SentinelList* list);
void free_list(SentinelList* list);

#endif // SENTINEL_LIST_H