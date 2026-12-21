/**
 * @file: main.c
 * @author: Rue Starsja
 * 
 * This is the main file of mvsh, the Modern Verbosh SHell.
 * 
 * mvsh is a shell designed for use with the Linux kernel, written to ease
 * debugging and troubleshooting for developers and technical users. It is the
 * core of a flexible modern environment that allows for finer control over
 * program output, increasing access to runtime information when you need it
 * and keeping things tidy when you don't.
 */
 // comments throughout created by referencing [23]
 

#include <pwd.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
// #include <errno.h> // [16]

#include "allocation.h"
#include "buffer.h"
#include "commands.h"


// [23]

/**
 * The entry function of mvsh.
 */
int main(void)
{
    Buffer mvsh_standard_in = calloc(MVSTDIO_BUFFER_SIZE, sizeof(char));
    __uid_t uid = getuid(); // [34,35,37]
    char *username = getpwuid(uid)->pw_name; // [34,36]
    bool is_running = true;
    while (is_running)
    {
        fprintf(
            stdout,
            "\x1b[32m\x1b[1m%s%s \x1b[0m", // [40,41]
            username,
            (getuid() == 0) ? "#" : "$"
        );
        char** argv = receive_command(mvsh_standard_in, stdin);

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
