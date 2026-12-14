/**
 * @file: commands.c
 * @author: Rue Starsja
 * 
 * This file contains functions for interacting with shell commands, including
 * parsing the text and executing the program.
 */


#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h> // [18]
#include <unistd.h>

#include "allocation.h"
#include "buffer.h"


/**
 * Read a shell command in from the provided stream to the provided `Buffer`,
 * and parse it into an `argv` array.
 * 
 * [NOTE] THAT THE RETURN VALUE OF THIS FUNCTION IS AN ALLOCATED ARRAY OF
 * OF ALLOCATED STRINGS. IT IS THE CALLER'S RESPONSIBILITY TO FREE THE
 * ASSOCIATED MEMORY BY USING `free_argv()` IN THIS FILE OR A SIMILAR METHOD.
 * 
 * @param[in,out] in_buf The `Buffer` to be used for buffering the input. It
 *     should be of size `MVSTDIO_BUFFER_SIZE` as defined in `buffer.h`.
 * @param[in] in_stream A pointer to the stream to read from.
 * 
 * @return Returns an array of strings (char**) which represents the
 *     `argv` for the command read. This array and its strings are dynamically
 *     allocated and *MUST BE FREED USING `free_argv()`*.
 */
char** receive_command(Buffer in_buf, FILE *restrict in_stream) // [24]
{

    char** argv = calloc(2, sizeof(char*));
    int argv_alloc = 2;
    int argv_size = 0;

    const int ARG_INIT_ALLOC = 8;
    char* arg = calloc(ARG_INIT_ALLOC, sizeof(char));
    int arg_alloc = 8;
    int arg_size = 0;

    // [TODO] implement a stack to check for quotes, and treat whitespace properly within quotes

    bool complete = false;
    while (!complete)
    {
        fgets(in_buf, MVSTDIO_BUFFER_SIZE, in_stream); // [2,4]

        for (int i = 0; (i < MVSTDIO_BUFFER_SIZE && !complete); ++i)
        {
            switch (in_buf[i])
            {
                case '\n':
                    if (arg_size > 0)
                        append_str_to_arr(arg, &argv, &argv_size, &argv_alloc);
                    complete = true;
                    break;
                
                case ' ':
                case '\t':
                    if (arg_size > 0)
                    {
                        append_str_to_arr(arg, &argv, &argv_size, &argv_alloc);
                        reset_str_alloc(ARG_INIT_ALLOC, &arg, &arg_size, &arg_alloc);
                    }
                    break;
                
                case '\0':
                    // let's just skip on out of here, assume we ran out of characters in the buffer and need to get a new set
                    i = MVSTDIO_BUFFER_SIZE;
                    break;
                
                default:
                    append_char_to_str(in_buf[i], &arg, &arg_size, &arg_alloc);
            }
        }
    }

    return argv;
}


/**
 * Free the memory for an array returned by the `receive_command()` function.
 * 
 * @param[in,out] argv The array to be freed. It should be a null-terminated
 *     array of `char*` strings. This function is only intended for use with
 *     the return values from `receive_command()` and is not guaranteed to work
 *     with any other values.
 */
void free_argv(char** argv)
{
    for (int i = 0 ; argv[i] != NULL ; ++i)
    {
        free(argv[i]);
    }
    free(argv);
}


/**
 * Execute an external program, waiting for the program to finish before
 * returning.
 * 
 * @param[in] argv The `argv` of the program to be executed, where `argv[0]` is
 *     the name of the program, and from `argv[1]` on are the arguments to be
 *     passed to that program.
 */
void execute_program(char** argv)
{
    pid_t pid = fork();
    if(pid != 0) // parent thread
    {
        int status;
        waitpid(
            pid,
            &status,
            0
        ); // [18]
    }
    else // child thread
    {
        if (execvp(argv[0], argv) == -1) // [13]
        {
            printf("Error executing program `%s` (most likely the command `%s` doesn't exist)\n", argv[0], argv[0]);
            exit(-1);
        }
    }
}
