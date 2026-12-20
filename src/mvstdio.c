/**
 * @file: mvstdio.c
 * @author: Rue Starsja
 *
 * ...
 */


#include <bits/types/idtype_t.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include <fcntl.h>

#include <errno.h>

#include "buffer.h"


int setup_mvstdio();
// void read_stdwrn();

int main() {
    setup_mvstdio();
}


/**
 * ...
 */
int setup_mvstdio()
{
    Buffer stdwrn_in_buf = calloc(MVSTDIO_BUFFER_SIZE, sizeof(char));

    // printf("%d\n", errno);

    // mkdir("/tmp/mvsh", 0700); // [14,27,28,29]

    int stdwrn_fd = 3;
    int stddbg_fd = 4;

    fprintf(
        stderr,
        "%s\n",
        strerror(errno)
    );
    FILE* stdwrn = fdopen(stdwrn_fd, "w"); // [6,25,32]
    fprintf(
        stderr,
        "%s\n",
        strerror(errno)
    );
    FILE* stddbg = fdopen(stddbg_fd, "w"); // [6,25,32]
    fprintf(
        stderr,
        "%s\n",
        strerror(errno)
    );
    FILE* stdwrn_read = fdopen(stdwrn_fd, "r"); // [6,25,32]
    fprintf(
        stderr,
        "%s\n",
        strerror(errno)
    );
    FILE* stddbg_read = fdopen(stddbg_fd, "r"); // [6,25,32]
    fprintf(
        stderr,
        "%s\n",
        strerror(errno)
    );

    if (stdwrn == NULL || stddbg == NULL || stdwrn_read == NULL || stddbg_read == NULL) // [26]
    {
        if (stdwrn == NULL) fprintf(
            stderr,
            "[WARNING] Could not initialize stdwrn for writing\n"
        );
        if (stddbg == NULL) fprintf(
            stderr,
            "[WARNING] Could not initialize stddbg for writing\n"
        );
        if (stdwrn_read == NULL) fprintf(
            stderr,
            "[WARNING] Could not initialize stdwrn for reading\n"
        );
        if (stddbg_read == NULL) fprintf(
            stderr,
            "[WARNING] Could not initialize stddbg for reading\n"
        );
        return -1;
    }

    fprintf(stdwrn, "Hello, world!\n");
    fgets(stdwrn_in_buf, MVSTDIO_BUFFER_SIZE, stdwrn_read);
    printf("%s\n", stdwrn_in_buf);



    fclose(stdwrn);
    fclose(stddbg);
    fclose(stdwrn_read);
    fclose(stddbg_read);

    return 0;
}


/**
 * ...
 */
void watch_mvstdio()
{

}


void read_stdwrn(FILE* stdwrn)
{
}
