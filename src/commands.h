/**
 * @file: commands.h
 * @author: Rue Starsja
 * 
 * This is the header file associated with `commands.c`. It contains the
 * function headers for each of the functions in the associated file.
 */


#include <stdio.h>

#include "buffer.h"

/// Read a shell command in from the provided stream to the provided `Buffer`,
/// and parse it into an `argv` array. (SEE WARNINGS IN `commands.c` !)
char** receive_command(Buffer in_buf, FILE *restrict in_stream);

/// Free the memory for an array returned by the `receive_command()` function.
void free_argv(char** argv);

/// Execute an external program, waiting for the program to finish before
/// returning.
void execute_program(char** argv);
