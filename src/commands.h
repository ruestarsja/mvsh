#include <stdio.h>

#include "buffer.h"

char** recieve_command(Buffer in_buf, FILE *restrict in_stream);
void free_argv(char** argv);
void execute_program(char** argv);