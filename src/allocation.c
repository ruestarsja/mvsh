#include <stdlib.h>

#include "allocation.h"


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