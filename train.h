/* ROINITA Valentin - 314CB */
#ifndef TRAIN_H
#define TRAIN_H

#include "sentinel_list.h"

void move_left(SentinelList* train);
void move_right(SentinelList* train);
void write(SentinelList* train, char data);
void clear_cell(SentinelList* train);
void clear_all(SentinelList* train);
void insert_left(SentinelList* train, char data);
void insert_right(SentinelList* train, char data);
Node* search_left(SentinelList* train, char* sequence);
Node* search_right(SentinelList* train, char* sequence);
Node* search_circular(SentinelList* train, char* sequence);
void show_current(SentinelList* train);
void show(SentinelList* train);

#endif // TRAIN_H