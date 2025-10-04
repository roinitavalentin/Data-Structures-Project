/* ROINITA Valentin - 314CB */
#include <string.h>
#include <stdio.h>
#include <sys/types.h>
#include "train.h"
#include "queue.h"

void execute_cmd(SentinelList *train, char* cmd, FILE *fout) {
    if(strncmp(cmd, "MOVE_LEFT", 9) == 0) {
        move_left(train);
    } else if(strncmp(cmd, "MOVE_RIGHT", 10) == 0) {
        move_right(train);
    } else if(strncmp(cmd, "SHOW", 4) == 0) {
        show_current(train);
    } else if(strncmp(cmd, "INSERT_RIGHT", 12) == 0) {
        char x = 0;
        sscanf(cmd, "INSERT_RIGHT %c", &x);
        insert_right(train, x);
    } else if(strncmp(cmd, "INSERT_LEFT", 11) == 0) {
        char x = 0;
        sscanf(cmd, "INSERT_LEFT %c", &x);
        insert_left(train, x);
    } else if(strncmp(cmd, "WRITE", 5) == 0) {
        char x = 0;
        sscanf(cmd, "WRITE %c", &x);
        write(train, x);
    } else if(strncmp(cmd, "CLEAR_CELL", 10) == 0) {
        clear_cell(train);
    } else if(strncmp(cmd, "CLEAR_ALL", 9) == 0) {
        clear_all(train);
    } else if(strncmp(cmd, "SEARCH_LEFT", 11) == 0) {
        char x[100];
        sscanf(cmd, "SEARCH_LEFT %s", x);
        Node *n = search_left(train, x);
        if (n == NULL) {
            fprintf(fout, "ERROR\n");
        }
    } else if(strncmp(cmd, "SEARCH_RIGHT", 12) == 0) {
        char x[100];
        sscanf(cmd, "SEARCH_RIGHT %s", x);
        Node *n = search_right(train, x);
        if (n == NULL) {
            fprintf(fout, "ERROR\n");
        }
    } else if(strncmp(cmd, "SEARCH", 6) == 0) {
        char x[100];
        sscanf(cmd, "SEARCH %s", x);
        Node *n = search_circular(train, x);
        if (n == NULL) {
            fprintf(fout, "ERROR\n");
        }
    }
}

int main() {
    FILE *fin;
    FILE *fout;
    int cmd_count;
    char *cmd = NULL;
    size_t cmd_len = 0;

    fin = fopen("tema1.in", "r");
    fout = fopen("tema1.out", "w");

    SentinelList *train = create_list(fout);
    Queue *queue = create_queue();

    fscanf(fin, "%d", &cmd_count);
    getline(&cmd, &cmd_len, fin);
    while ((getline(&cmd, &cmd_len, fin)) != -1) {   
        if(strncmp(cmd, "EXECUTE", 7) == 0) {
            char *dq_cmd = dequeue(queue);
            execute_cmd(train, dq_cmd, fout);
            free(dq_cmd);
        } else if(strncmp(cmd, "SWITCH", 6) == 0) {
            reverse_queue(queue);
        } else if(strncmp(cmd, "SHOW_CURRENT", 12) == 0) {
            show_current(train);
        } else if(strncmp(cmd, "SHOW", 4) == 0) {
            show(train);
        } else {
            enqueue(queue, cmd);
        }
    }

    free_list(train);
    free_queue(queue);
    fclose(fin);
    fclose(fout);
    if (cmd) {
        free(cmd);
    }

    return 0;
}
