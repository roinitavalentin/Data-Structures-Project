/* ROINITA Valentin - 314CB */
#include "sentinel_list.h"
#include "train.h"
#include <string.h>

void move_left(SentinelList* train) {
    if(train->current != train->sentinel) {
        move_pointer_left(train);
    } else {
        train->current = train->sentinel->prev;
    }
}

void move_right(SentinelList* train) {
    if(train->current != train->sentinel->prev) {
        move_pointer_right(train);
    } else {
        insert_node_right(train, '#');
    }
}

void write(SentinelList* train, char data) {
    train->current->data = data;
}

void clear_cell(SentinelList* train) {
    if(train->current != train->sentinel) {
        delete_node(train);
    }
}

void clear_all(SentinelList* train) {
    delete_all_nodes(train);
}

void insert_left(SentinelList* train, char data) {
    insert_node_left(train, data);
}

void insert_right(SentinelList* train, char data) {
    insert_node_right(train, data);
}

Node* search_left(SentinelList* train, char* sequence) {
    Node* temp = train->current;
    int sequence_length = strlen(sequence);
    int index = 0;

    while(temp != train->sentinel) {
        if(temp->data == sequence[index]) {
            index++;
            if(index == sequence_length) {
                train->current = temp;
                return temp;
            }
        } else {
            index = 0;
        }
        temp = temp->prev;
    }
    return NULL;
}

Node* search_right(SentinelList* train, char* sequence) {
    Node* temp = train->current;
    int sequence_length = strlen(sequence);
    int index = 0;

    while(temp != train->sentinel) {
        if(temp->data == sequence[index]) {
            index++;
            if(index == sequence_length) {
                train->current = temp;
                return temp;
            }
        } else {
            index = 0;
        }
        temp = temp->next;
    }
    return NULL;
}

Node* search_circular(SentinelList* train, char* sequence) {
    Node* temp = train->current;
    Node* start = NULL;
    int sequence_length = strlen(sequence);
    int index = 0;

    do {
        if(temp->data == sequence[index]) {
            if(index == 0) {
                start = temp;
            }
            index++;
            if(index == sequence_length) {
                train->current = start;
                return start;
            }
        } else {
            index = 0;
            start = NULL;
        }
        temp = temp->next;
        if(temp == train->sentinel) {
            temp = temp->next;
        }
    } while(temp != train->current);
    return NULL;
}

void show_current(SentinelList* train) {
    fprintf(train->fout, "%c\n", train->current->data);
}

void show(SentinelList* train) {
    Node* temp = train->sentinel;
    
    do {
        if (temp == train->current) {
            fprintf(train->fout, "|");
        }
        fprintf(train->fout, "%c", temp->data);
        if (temp == train->current) {
            fprintf(train->fout, "|");
        }
        temp = temp->next;
    } while(temp != train->sentinel);
    fprintf(train->fout, "\n");
}