/**
 * @file: buffer.h
 * @author: Rue Starsja
 * 
 * This is the header file associated with `buffer.c`. It contains the
 * definition of the `MVSTDIO_BUFFER_SIZE` macro and the `Buffer` type alias,
 * as well as the function headers for each of the functions in the associated
 * file. 
 */


#include <stdbool.h>

/// The size, in `char`-sized slots, to be used for all values using the
/// `Buffer` type.
#define MVSTDIO_BUFFER_SIZE 16

/// A character buffer. Should be of the size `MVSTDIO_BUFFER_SIZE`. Can be
/// used with the functions in `buffer.h`.
typedef char* Buffer; // [7]

/// Determine if a `Buffer` is empty.
bool is_empty(Buffer buf);

/// Empty the contents of a `Buffer`.
void clear_buffer(Buffer buf);
