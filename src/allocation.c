/**
 * @file: allocation.c
 * @author: Rue Starsja
 * 
 * This file contains functions for interacting with dynamically allocated
 * memory. It currently contains functions pertaining to strings (char*) and
 * arrays of strings (char**) which maintain a static size and content size,
 * being reallocated as needed to accomodate new content.
 */
 

#include <stdlib.h>

#include "allocation.h"


/**
 * Append a character to a string, growing the string's allocation if needed
 * using `calloc`.
 * 
 * @param[in] c The character to be appended.
 * @param[in,out] string_ref A reference to the string the character is to be
 *     appended to. Its allocation may be grown to accomodate the new
 *     character, possibly resulting in its memory address being modified.
 * @param[in,out] string_size_ref A reference to an `int` storing the length of
 *     the actual contents of the string in characters, not counting the null
 *     terminator(s). It will be incremented to reflect the new character.
 * @param[in,out] alloc_size_ref A reference to an `int` storing the size of
 *     the string allocation as a number of `char`-sized spaces. It will be
 *     increased to reflect the new allocation size if the allocation needs to
 *     be grown, and unchanged otherwise.
 */
void append_char_to_str(char c, char** string_ref, int* string_size_ref, int* alloc_size_ref)
{
    if (*string_size_ref + 1 >= *alloc_size_ref)
        grow_str_alloc(string_ref, alloc_size_ref);
    (*string_ref)[(*string_size_ref)++] = c; // [12]
}


/**
 * Append a string to an array, growing the array's allocation if needed using
 * `calloc`.
 * 
 * @param[in] s The string (`char*`) to be appended.
 * @param[in,out] array_ref A reference to the null-terminated array the string
 *     is to be appended to. Its allocation may be grown to accomodate the new
 *     string, possibly resulting in its memory address being modified.
 * @param[in,out] array_size_ref A reference to an `int` storing the length of
 *     the actual contents of the array as a number of strings, not counting
 *     the null terminator(s). It will be incremented to reflect the new
 *     string.
 * @param[in,out] alloc_size_ref A reference to an `int` storing the size of
 *     the array allocation as a number of (`char*`)-sized spaces. It will be
 *     increased to reflect the new allocation size if the allocation needs to
 *     be grown, and unchanged otherwise.
 */
void append_str_to_arr(char* s, char*** array_ref, int* array_size_ref, int* alloc_size_ref)
{
    if (*array_size_ref + 1 >= *alloc_size_ref)
        grow_arr_alloc(array_ref, alloc_size_ref);
    (*array_ref)[(*array_size_ref)++] = s; // [12]
}


/**
 * Grow a string (`char*`) allocation to double the size using `calloc`.
 * 
 * Calling this function with a string results in the string's memory address
 * being changed.
 * 
 * @param[in,out] string_ref A reference to the string allocation to be grown.
 *     It will be updated to point to the string's new location.
 * @param[in,out] alloc_size_ref A reference to an `int` storing the size of
 *     the string allocation as a number of `char`-sized spaces. It will be
 *     increased to reflect the new allocation size.
 */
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


/**
 * Grow a string array (`char**`) allocation to double the size using `calloc`.
 * 
 * Calling this function with an array results in the array's memory address
 * being changed.
 * 
 * @param[in,out] array_ref A reference to the array allocation to be grown. It
 *     will be updated to point to the array's new location.
 * @param[in,out] alloc_size_ref A reference to an `int` storing the size of
 *     the array allocation as a number of (`char*`)-sized spaces. It will be
 *     increased to reflect the new allocation size.
 */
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


/**
 * Point a given string pointer (`char*`) to a new string allocation, and reset
 * the related counters.
 *
 * [NOTE] THAT CALLING THIS FUNCTION LEAVES THE ALLOCATION PREVIOUSLY POINTED
 * TO BY `string_ref` FLOATING. IT IS THE CALLER'S RESPONSIBILITY TO HANDLE
 * THIS PRIOR TO CALLING THIS FUNCTION.
 * 
 * @param[in] new_alloc_size The size to set the new allocation to, as a number
 *     of `char`-sized spaces.
 * @param[in,out] string_ref A reference to the string pointer to be redirected
 *     to the new allocation. It will be updated to point to the new
 *     allocation, *LEAVING THE EXISTING ALLOCATION FLOATING*.
 * @param[in,out] string_size_ref A reference to an `int` storing the length of
 *     the actual contents of the existing string in characters, not counting
 *     the null terminator(s). It will be reset to zero (`0`).
 * @param[in,out] alloc_size_ref A reference to an `int` storing the size of
 *     the existing string allocation as a number of `char`-sized spaces. It
 *     will be set to the provided `new_alloc_size` to reflect the size of the
 *     new allocation.
 */
void reset_str_alloc(int new_alloc_size, char** string_ref, int* string_size_ref, int* alloc_size_ref)
{
    *string_ref = calloc(new_alloc_size, sizeof(char));
    *string_size_ref = 0;
    *alloc_size_ref = new_alloc_size;
}
