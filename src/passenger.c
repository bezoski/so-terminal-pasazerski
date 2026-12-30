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
#include "semaphores.h"
#include "shared_memory.h"

/* Nazwa roli wypisywana w komunikatach */
#define ROLE_NAME "PASAZER"

int main(void)
{
    int direction;
    char gender;
    char text[100];
    TerminalState *state;
    int sem_id;
    int shm_id;

    sem_id = open_semaphores();

    shm_id = open_shared_memory();
    if (shm_id == -1)
        return EXIT_FAILURE;

    state = attach_shared_memory(shm_id);
    if (state == NULL)
        return EXIT_FAILURE;
    
    srand(time(NULL) + getpid());

    direction = rand() % DIRECTIONS_COUNT + 1;
    gender = (rand() % 2 == 0) ? 'K' : 'M';

    snprintf(text, sizeof(text), "wchodzi do terminala (kierunek %d, plec %c)", direction, gender);
    log_message(COLOR_CYAN, ROLE_NAME, text);

    lock_semaphore(sem_id, SEM_MUTEX);
    state->entered_passengers++;
    unlock_semaphore(sem_id, SEM_MUTEX);

    detach_shared_memory(state);

    return 0;
}