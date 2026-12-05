/*
 * errors.c
 *
 * Obsługa błędów wywołań systemowych.
 */

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "errors.h"

void fatal_error(const char *description)
{
    /* Zapamiętanie kodu błędu przed wywołaniem innych funkcji */
    int saved_errno = errno;

    fprintf(stderr, "[PID %d] ", (int)getpid());

    errno = saved_errno;
    perror(description);

    exit(EXIT_FAILURE);
}
