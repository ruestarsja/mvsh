#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include <sys/wait.h> // [18]
// #include <errno.h> // [16]

#define MVSTDIO_BUFFER_SIZE 16


typedef char* Buffer; // [7]


bool is_empty(Buffer buf);
void clear_buffer(Buffer buf);
char** recieve_command(Buffer in_buf, FILE *restrict in_stream);
void free_argv(char** argv);
void append_char_to_str(char c, char** string_ref, int* string_size_ref, int* alloc_size_ref);
void append_str_to_arr(char* s, char*** array_ref, int* array_size_ref, int* alloc_size_ref);
void grow_str_alloc(char** string_ref, int* alloc_size_ref);
void grow_arr_alloc(char*** array_ref, int* alloc_size_ref);
void reset_str_alloc(int new_alloc_size, char** string_ref, int* string_size_ref, int* alloc_size_ref);
void execute_program(char** argv);


int main(void)
{
    Buffer mvsh_standard_in = calloc(MVSTDIO_BUFFER_SIZE, sizeof(char));

    // Buffer mvsh_standard_out = calloc(MVSTDIO_BUFFER_SIZE, sizeof(char));
    // Buffer mvsh_standard_error = calloc(MVSTDIO_BUFFER_SIZE, sizeof(char));
    // Buffer mvsh_standard_warn = calloc(MVSTDIO_BUFFER_SIZE, sizeof(char));
    // Buffer mvsh_standard_debug = calloc(MVSTDIO_BUFFER_SIZE, sizeof(char));

    // void* stdwrn_write = fopen("stdwrn", "a+"); // [3,6]
    // void* stdwrn_read = fopen("stdwrn", "r"); // [3,6]

    // void* stddbg_write = fopen("stddbg", "a+"); // [3,6]
    // void* stddbg_read = fopen("stddbg", "r"); // [3,6]

    // char usr[64] = "user";
    // char devname[128] = "mydevicename";
    // char pwd[4096] = "/"; // [5]
    bool is_running = true;

    while (is_running)
    {
        fprintf(
            stdout,
            "$ "
        );
        // fflush(stdout);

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
        // else if (strcmp(argv[0], "pwd") == 0)
        // {
        //     // [NOTE] this handling of pwd is temporary as a means to test the cd command
        //     char *pwd = getcwd(NULL, 0); // [17]
        //     fprintf(
        //         stdout,
        //         "%s\n",
        //         pwd
        //     );
        //     free(pwd);
        // }
        else
            execute_program(argv);

        free_argv(argv);
    }

    free(mvsh_standard_in);
    
    return EXIT_SUCCESS;
}


bool is_empty(Buffer buf)
{
    bool is_empty = true;
    for (int i = 0; i < MVSTDIO_BUFFER_SIZE; ++i)
        if (buf[i] != 0)
            is_empty = false;
    
    return is_empty;
}


void clear_buffer(Buffer buf)
{
    for (int i = 0; i < MVSTDIO_BUFFER_SIZE; ++i)
        buf[i] = 0;
}


// [NOTE] `FILE *restrict` is literally just copied from the fgets() stream parameter;
// I haven't bothered to learn what exactly it means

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


void append_char_to_str(char c, char** string_ref, int* string_size_ref, int* alloc_size_ref)
{
    if (*string_size_ref + 1 >= *alloc_size_ref)
        grow_str_alloc(string_ref, alloc_size_ref);
    (*string_ref)[(*string_size_ref)++] = c; // [12]
}


void append_str_to_arr(char* s, char*** array_ref, int* array_size_ref, int* alloc_size_ref)
{
    if (*array_size_ref + 1 >= *alloc_size_ref)
        grow_arr_alloc(array_ref, alloc_size_ref);
    (*array_ref)[(*array_size_ref)++] = s; // [12]
}


void grow_str_alloc(char** string_ref, int* alloc_size_ref) // [11]
{
    int old_alloc_size = *alloc_size_ref;
    *alloc_size_ref = (*alloc_size_ref) * 2;
    if (*alloc_size_ref == 0)
        *alloc_size_ref = 2;
    char* string_copy = calloc(*alloc_size_ref, sizeof(char));
    for (int i = 0 ; i < old_alloc_size ; ++i)
        string_copy[i] = (*string_ref)[i];
    free(*string_ref);
    *string_ref = string_copy;
}


void grow_arr_alloc(char*** array_ref, int* alloc_size_ref)
{
    int old_alloc_size = *alloc_size_ref;
    *alloc_size_ref = (*alloc_size_ref) * 2;
    if (*alloc_size_ref == 0)
        *alloc_size_ref = 2;
    char** array_copy = calloc(*alloc_size_ref, sizeof(char*));
    for (int i = 0 ; i < old_alloc_size ; ++i)
        array_copy[i] = (*array_ref)[i];
    free(*array_ref);
    *array_ref = array_copy;
}


void reset_str_alloc(int new_alloc_size, char** string_ref, int* string_size_ref, int* alloc_size_ref)
{
    *string_ref = calloc(new_alloc_size, sizeof(char));
    *string_size_ref = 0;
    *alloc_size_ref = new_alloc_size;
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
