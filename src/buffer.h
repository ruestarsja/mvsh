#include <stdbool.h>

#define MVSTDIO_BUFFER_SIZE 16

typedef char* Buffer; // [7]

bool is_empty(Buffer buf);
void clear_buffer(Buffer buf);
