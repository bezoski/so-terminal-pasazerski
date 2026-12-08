/*
 * director.c
 *
 * Proces główny symulacji – Dyrektor portu.
 */

#include <stdio.h>

#include "common.h"
#include "log.h"

/* Nazwa roli wypisywana w komunikatach */
#define ROLE_NAME "DYREKTOR"

int main(void)
{
    char text[100];

    log_message(COLOR_GREEN, ROLE_NAME, "start symulacji");

    snprintf(text, sizeof(text), "liczba kierunkow: %d (w tym Schengen: %d)",
             DIRECTIONS_COUNT, SCHENGEN_DIRECTIONS);
    log_message(COLOR_GREEN, ROLE_NAME, text);

    log_message(COLOR_GREEN, ROLE_NAME, "koniec symulacji");

    return 0;
}
