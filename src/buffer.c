/**
 * @file: buffer.c
 * @author: Rue Starsja
 * 
 * This file contains the functions for interacting with the `Buffer` (`char*`)
 * type found in `buffer.h`.
 */
 

#include <stdbool.h>

#include "buffer.h"


/**
 * Determine if a `Buffer` is empty.
 * 
 * @param[in] buf The `Buffer` to be checked. It should be of size
 * `MVSTDIO_BUFFER_SIZE` as defined in `buffer.h`.
 * 
 * @return Returns `true` if the `Buffer` is empty, and `false` otherwise.
 */
bool is_empty(Buffer buf)
{
    bool is_empty = true;
    for (int i = 0; i < MVSTDIO_BUFFER_SIZE; ++i)
        if (buf[i] != 0)
            is_empty = false;
    
    return is_empty;
}


/**
 * Empty the contents of a `Buffer`.
 * 
 * @param[in,out] buf The `Buffer` to be emptied. It should be of size
 *     `MVSTDIO_BUFFER_SIZE` as defined in `buffer.h`. Each element will be set
 *     to the null terminator character, `\0`.
 */
void clear_buffer(Buffer buf)
{
    for (int i = 0; i < MVSTDIO_BUFFER_SIZE; ++i)
        buf[i] = 0;
}
