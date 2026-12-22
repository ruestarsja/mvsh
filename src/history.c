/**
 * @file: history.c
 * @author: Rue Starsja
 * 
 * ...
 */


#include <fcntl.h>
#include <pwd.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "commands.h"
#include "history.h"


/// ...
#define HISTORY_FILEPATH_MAX_LENGTH 53 // 6 + 32 + 14 + 1 = 53 chars // [38]


/**
 * ...
 * 
 * [NOTE] THAT THE RETURN VALUE OF THIS FUNCTION IS A FILE STREAM OPENED WITH
 * `stdio.h`'s `fopen()` FUNCTION. IT IS THE CALLER'S RESPONSIBILITY TO CLOSE
 * THE FUNCTION BY USING `close_history()` IN THIS FILE OR A SIMILAR METHOD.
 * 
 * @param uid ...
 * 
 * @return ...
 */
History initialize_history(__uid_t uid)
{
    char *histfilepath = calloc(HISTORY_FILEPATH_MAX_LENGTH, sizeof(char)); // [39]
    if (uid == 0)
        strcpy(histfilepath, "/root/.mvsh_history");
    else
    {
        char *user = getpwuid(uid)->pw_name; // [34,35,36,37]
        strcpy(histfilepath, "/home/"); // 6 chars // [39]
        strcat(histfilepath, user); // limit 32 chars // [38,39]
        strcat(histfilepath, "/.mvsh_history"); // 14 chars // [39]
    }

    History hist = {
        .filepath = histfilepath,
        .append = fopen(histfilepath, "a"), // [25]
        .read = fopen(histfilepath, "r")
    };
    if (hist.append == NULL || hist.read == NULL)
    {
        fprintf(stderr, "[ERROR] Could not initialize history. Exiting.\n");
        exit(EXIT_FAILURE);
    }
    return hist;
}


/**
 * ...
 * 
 * @param command ...
 * @param history ...
 */
void log_command(char* command, History* history)
{
    fprintf(history->append, "%s", command);
    fflush(history->append);
}


/**
 * ...
 * 
 * @param output_stream ...
 * @param history ...
 */
void print_history(FILE *restrict output_stream, History* history)
{
    fflush(history->append);
    fclose(history->append);
    rewind(history->read);

    int i = 1;
    bool needs_index = true;
    char ch; // [43]

    while ((ch = fgetc(history->read)) != EOF) // [43]
    {
        if (needs_index)
        {
            fprintf(output_stream, "%d ", i);
            i++;
            needs_index = false;
        }
        if (ch == '\n')
            needs_index = true;
        fputc(ch, output_stream); // [43]
    }

    freopen(history->filepath, "a", history->append);
}


/**
 * ...
 * 
 * @param n ...
 * @param history ...
 */
void rerun_nth_command(int n, History *history, bool* is_running, int uid)
{
    // printf("[INFO] Rerunning %dth command\n", n);
    if (n < 1)
        fprintf(
            stderr,
            "[ERROR] Internal: `rerun_nth_command` called with n = %d (should be n >= 1)\n",
            n
        );

    // [TODO] Improve this using one of the ideas from [45]
    // fflush(history->append);
    // fclose(history->append);
    rewind(history->read);
    int fd = fileno(history->read);

    int i = 1;
    
    int save_flags = fcntl(fd, F_GETFL, 0); // [48]
    int temp_flags = save_flags | O_NONBLOCK; // [48]
    fcntl(fd, F_SETFL, temp_flags); // [48]
    
    while (i < n)
    {
        // printf("[INFO] i = %d\n", i);
        int ch = fgetc(history->read);
        if (ch == EOF)
        {
            fprintf(stderr, "[ERROR] There aren't that many history entries.\n");
            return;
        }
        if (ch == '\n')
            i++;
    }

    fcntl(fd, F_SETFL, save_flags); // [48]

    
    Buffer buf = calloc(MVSTDIO_BUFFER_SIZE, sizeof(char));
    char** argv = receive_command(
        buf,
        history->read,
        false,
        history
    );

    // freopen(history->filepath, "a", history->append);

    run_command(argv, is_running, history, uid);
}


/**
 * ...
 * 
 * @param history ...
 * @param uid ...
 * 
 * @return ...
 */
int destroy_history(History* history, __uid_t uid)
{
    int ret = 0;
    close_history(history);
    if (remove(history->filepath) != 0)
        ret = 1;
    *history = initialize_history(uid);
    return ret;
}


/**
 * ...
 * 
 * @param history ...
 */
void close_history(History* history)
{
    fflush(history->append);
    fclose(history->read);
    fclose(history->append);
}
