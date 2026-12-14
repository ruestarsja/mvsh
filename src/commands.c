#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h> // [18]
#include <unistd.h>

#include "allocation.h"
#include "buffer.h"


// [WARNING] THE CALLER IS RESPONSIBLE FOR FREEING THE RETURNED ARRAY ONCE IT IS NO LONGER NEEDED

char** recieve_command(Buffer in_buf, FILE *restrict in_stream)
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


void free_argv(char** argv)
{
    for (int i = 0 ; argv[i] != NULL ; ++i)
    {
        free(argv[i]);
    }
    free(argv);
}


void execute_program(char** argv)
{
    // fprintf(
    //     stdout,
    //     "Executing program with argv: ["
    // );
    // for (int i = 0 ; argv[i] != NULL ; ++i)
    //     fprintf(
    //         stdout,
    //         "\"%s\", ",
    //         argv[i]
    //     );
    // fprintf(
    //     stdout,
    //     "NULL]\n"
    // );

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