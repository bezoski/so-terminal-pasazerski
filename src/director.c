/*
 * director.c
 *
 * Proces główny symulacji – Dyrektor portu.
 */

#include <stdio.h>
#include <unistd.h>

#include "common.h"

int main(void)
{
    printf("Dyrektor portu (PID %d): start symulacji\n", (int)getpid());
    printf("Liczba kierunkow: %d (w tym Schengen: %d)\n",
            DIRECTIONS_COUNT, SCHENGEN_DIRECTIONS);
    printf("Dyrektor portu: koniec symulacji\n");

    return 0;
}
