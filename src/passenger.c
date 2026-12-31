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

/* Dane pasażera */
typedef struct {
    int direction; /* kierunek lotu (1-5) */
    char gender;   /* płeć: K lub M */
    int baggage;   /* masa bagażu w kilogramach */
    int vip;       /* 1 - VIP, 0 - zwykły pasażer */
} Passenger;

/* Losuje dane pasażera. */
static void draw_passenger(Passenger *passenger, int vip_chance)
{
    passenger->direction = rand() % DIRECTIONS_COUNT + 1;
    passenger->gender = (rand() % 2 == 0) ? 'K' : 'M';
    passenger->baggage = rand() % MAX_BAGGAGE + 1;
    passenger->vip = (rand() % 100 < vip_chance) ? 1 : 0;
}

/*
 * Odprawa biletowo-bagażowa w kiosku samoobsługowym.
 * Zwraca 0 albo -1, gdy bagaż przekracza limit dla danego lotu.
 */
static int check_in(const Passenger *passenger, TerminalState *state, int sem_id)
{
    int limit = state->params.baggage_limit[passenger->direction - 1];
    int accepted = (passenger->baggage <= limit);
    char text[100];

    lock_semaphore(sem_id, SEM_MUTEX);
    if (accepted)
        state->accepted_passengers++;
    else
        state->rejected_passengers++;
    unlock_semaphore(sem_id, SEM_MUTEX);

    snprintf(text, sizeof(text), "%s (bagaz %d kg, limit %d kg)",
             accepted ? "przechodzi odprawe" : "wraca do terminala",
             passenger->baggage, limit);
    log_message(COLOR_CYAN, ROLE_NAME, text);

    return accepted ? 0 : -1;
}

int main(void)
{
    Passenger passenger;
    char text[100];
    TerminalState *state;
    int sem_id;
    int shm_id;

    sem_id = open_semaphores();
    set_log_semaphores(sem_id);

    shm_id = open_shared_memory();
    if (shm_id == -1)
        return EXIT_FAILURE;

    state = attach_shared_memory(shm_id);
    if (state == NULL)
        return EXIT_FAILURE;
    
    srand(time(NULL) + getpid());
    draw_passenger(&passenger, state->params.vip_chance);

    snprintf(text, sizeof(text), "wchodzi do terminala (kierunek %d, plec %c%s)",
            passenger.direction, passenger.gender, passenger.vip ? ", VIP" : "");
    log_message(COLOR_CYAN, ROLE_NAME, text);

    lock_semaphore(sem_id, SEM_MUTEX);
    state->entered_passengers++;
    unlock_semaphore(sem_id, SEM_MUTEX);

    if (check_in(&passenger, state, sem_id) == -1) {
        detach_shared_memory(state);
        return 0;
    }

    detach_shared_memory(state);

    return 0;
}