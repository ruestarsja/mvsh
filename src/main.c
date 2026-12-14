#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
// #include <errno.h> // [16]

#include "allocation.h"
#include "buffer.h"
#include "commands.h"


void execute_program(char** argv);


int main(void)
{
    Buffer mvsh_standard_in = calloc(MVSTDIO_BUFFER_SIZE, sizeof(char));
    bool is_running = true;
    while (is_running)
    {
        fprintf(stdout, "$ ");
        char** argv = recieve_command(mvsh_standard_in, stdin);

        if (strcmp(argv[0], "exit") == 0)
            is_running = false;
        else if (strcmp(argv[0], "cd") == 0)
        {
            if (chdir(argv[1]) < 0) // [14,15]
                // [TODO] properly handle the error here using errno // [16]
                fprintf(
                    stderr,
                    "cd encountered an error. mvsh error handling is currently quite subpar. Sorry!\n"
                );
        }
        else
            execute_program(argv);

        free_argv(argv);
    }
    free(mvsh_standard_in);
    return EXIT_SUCCESS;
}
