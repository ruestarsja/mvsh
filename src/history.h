/**
 * @file: history.h
 * @author: Rue Starsja
 * 
 * ...
 */

 #include <stdbool.h>
#include <stdio.h>

#ifndef HISTORY // [44]
/// ...
typedef struct History {
    char* filepath;
    FILE *restrict append;
    FILE *restrict read;
} History;
#define HISTORY
#endif

/// ...
History initialize_history(__uid_t uid);

/// ...
void log_command(char* command, History* history);

/// ...
void print_history(FILE *restrict output_stream, History* history);

/// ...
void rerun_nth_command(int n, History* history, bool* is_running, int uid);

/// ...
int destroy_history(History* history, __uid_t uid);

/// ...
void close_history(History* history);
