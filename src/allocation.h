/**
 * @file: allocation.h
 * @author: Rue Starsja
 * 
 * This is the header file associated with `allocation.c`. It contains the
 * function headers for each of the functions in the associated file.
 */


/// Append a character to a string, growing the string's allocation if needed
/// using `calloc`.
void append_char_to_str(char c, char** string_ref, int* string_size_ref, int* alloc_size_ref);

/// Append a string to an array, growing the array's allocation if needed using
/// `calloc`.
void append_str_to_arr(char* s, char*** array_ref, int* array_size_ref, int* alloc_size_ref);

/// Grow a string (`char*`) allocation to double the size using `calloc`.
void grow_str_alloc(char** string_ref, int* alloc_size_ref);

/// Grow a string array (`char**`) allocation to double the size using
/// `calloc`.
void grow_arr_alloc(char*** array_ref, int* alloc_size_ref);

/// Point a given string pointer (`char*`) to a new string allocation, and
/// reset the related counters. (SEE WARNINGS IN `allocation.c` !)
void reset_str_alloc(int new_alloc_size, char** string_ref, int* string_size_ref, int* alloc_size_ref);
