#include <stdbool.h>

#include "buffer.h"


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