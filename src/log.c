/*
 * log.c
 *
 * Wypisywanie komunikatów symulacji.
 */

#include <stdio.h>
#include <unistd.h>

#include "errors.h"
#include "log.h"

/* Maksymalna długość jednej linii komunikatu */
#define LOG_BUFFER_SIZE 512

void log_message(const char *color, const char *role, const char *text)
{
    char line[LOG_BUFFER_SIZE];
    int length;

    length = snprintf(line, sizeof(line), "%s[%s %d] %s%s\n",
                      color, role, (int)getpid(), text, COLOR_RESET);
    if (length >= (int)sizeof(line))
        length = sizeof(line) - 1;

    /* Jedno wywołanie write, aby komunikaty różnych procesów
       nie mieszały się ze sobą */
    if (write(STDOUT_FILENO, line, length) == -1)
        fatal_error("write");
}
