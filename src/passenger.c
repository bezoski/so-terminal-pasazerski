/*
 * passenger.c
 *
 * Proces pasażera odlatującego.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "common.h"
#include "log.h"

/* Nazwa roli wypisywana w komunikatach */
#define ROLE_NAME "PASAZER"

int main(void)
{
    int direction;
    char gender;
    char text[100];
    
    srand(time(NULL) + getpid());

    direction = rand() % DIRECTIONS_COUNT + 1;
    gender = (rand() % 2 == 0) ? 'K' : 'M';

    snprintf(text, sizeof(text), "wchodzi do terminala (kierunek %d, plec %c)", direction, gender);
    log_message(COLOR_CYAN, ROLE_NAME, text);

    return 0;
}