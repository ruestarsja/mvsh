#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>

#define MVSTDIO_BUFFER_SIZE 2048


typedef char* Buffer; // [7]


bool is_empty(Buffer);
void clear_buffer(Buffer);


int main(void)
{
    Buffer mvsh_standard_in = calloc(MVSTDIO_BUFFER_SIZE, sizeof(char));

    Buffer mvsh_standard_out = calloc(MVSTDIO_BUFFER_SIZE, sizeof(char));
    Buffer mvsh_standard_error = calloc(MVSTDIO_BUFFER_SIZE, sizeof(char));
    Buffer mvsh_standard_warn = calloc(MVSTDIO_BUFFER_SIZE, sizeof(char));
    Buffer mvsh_standard_debug = calloc(MVSTDIO_BUFFER_SIZE, sizeof(char));

    // void* stdwrn_write = fopen("stdwrn", "a+"); // [3,6]
    // void* stdwrn_read = fopen("stdwrn", "r"); // [3,6]

    // void* stddbg_write = fopen("stddbg", "a+"); // [3,6]
    // void* stddbg_read = fopen("stddbg", "r"); // [3,6]

    char usr[64] = "user";
    char devname[128] = "mydevicename";
    char pwd[4096] = "/"; // [5]
    bool is_running = true;

    while (is_running)
    {
        printf(
            "%s@%s:%s%c ",
            usr,
            devname,
            pwd,
            strcmp(usr, "root") == 0 ? '#' : '$'
        );
        
        fgets(mvsh_standard_in, MVSTDIO_BUFFER_SIZE, stdin); // [2,4]
        printf("%s", mvsh_standard_in);

        if (strcmp(mvsh_standard_in, "exit\n") == 0) // our first interaction!
            is_running = false;
    }
    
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
