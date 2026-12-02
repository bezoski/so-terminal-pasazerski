/*
 * dyrektor.c
 *
 * Proces główny symulacji – Dyrektor portu.
 */

#include <stdio.h>
#include <unistd.h>

#include "wspolne.h"

int main(void)
{
    printf("Dyrektor portu (PID %d): start symulacji\n", (int)getpid());
    printf("Liczba kierunkow: %d (w tym Schengen: %d)\n",
            LICZBA_KIERUNKOW, LICZBA_KIERUNKOW_SCHENGEN);
    printf("Dyrektor portu: koniec symulacji\n");

    return 0;
}
