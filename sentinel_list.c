/* ROINITA Valentin - 314CB */
#include <stdio.h>
#include <stdlib.h>

#include "sentinel_list.h"

Node* create_node(char data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = NULL;
    return new_node;
}

SentinelList* create_list(FILE *fout) {
    SentinelList* new_list = (SentinelList*)malloc(sizeof(SentinelList));
    new_list->fout = fout;
    Node* sentinel = create_node('#');  // Create sentinel node
    sentinel->next = sentinel;  // Point sentinel's next and prev pointers to itself
    sentinel->prev = sentinel;
    new_list->sentinel = sentinel;
    new_list->current = sentinel;
    return new_list;
}

void add_node(SentinelList* list, char data) {
    Node* new_node = create_node(data);
    new_node->prev = list->sentinel->prev;
    new_node->next = list->sentinel;
    list->sentinel->prev->next = new_node;
    list->sentinel->prev = new_node;
}

void move_pointer_left(SentinelList* list) {
    if(list->current != list->sentinel) {
        list->current = list->current->prev;
    }
}

void move_pointer_right(SentinelList* list) {
    if(list->current->next != list->sentinel) {
        list->current = list->current->next;
    }
}

void delete_node(SentinelList* list) {
    if(list->current != list->sentinel) {
        Node* temp = list->current;
        list->current->prev->next = list->current->next;
        list->current->next->prev = list->current->prev;
        list->current = list->current->next;
        free(temp);
    }
}

void insert_node_left(SentinelList* list, char data) {
    if(list->current != list->sentinel) {
        Node* new_node = create_node(data);
        new_node->prev = list->current->prev;
        new_node->next = list->current;
        list->current->prev->next = new_node;
        list->current->prev = new_node;
        list->current = new_node;
    } else {
        fprintf(list->fout, "ERROR\n");
    }
}

void insert_node_right(SentinelList* list, char data) {
    Node* new_node = create_node(data);
    new_node->prev = list->current;
    new_node->next = list->current->next;
    list->current->next->prev = new_node;
    list->current->next = new_node;
    list->current = list->current->next;
}

void delete_all_nodes(SentinelList* list) {
    list->current = list->sentinel->next;
    while(list->current != list->sentinel) {
        delete_node(list);
    }
}

Node* get_current_node(SentinelList* list) {
    return list->current;
}

void free_list(SentinelList* list) {
    delete_all_nodes(list);
    free(list->sentinel);
    free(list);
}