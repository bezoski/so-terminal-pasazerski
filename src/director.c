/*
 * director.c
 *
 * Proces główny symulacji – Dyrektor portu.
 */

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#include "common.h"
#include "errors.h"
#include "log.h"
#include "params.h"
#include "semaphores.h"
#include "shared_memory.h"

/* Nazwa roli wypisywana w komunikatach */
#define ROLE_NAME "DYREKTOR"

/*
 * Zamienia tekst na liczbę całkowitą z zakresu [min, max].
 * Zwraca 0 i zapisuje wynik w *value albo -1, gdy tekst nie jest
 * poprawną liczbą lub liczba jest spoza zakresu.
 */
static int parse_int(const char *str, int min, int max, int *value)
{
    char *end;
    long number;

    errno = 0;
    number = strtol(str, &end, 10);

    if (errno != 0 || end == str || *end != '\0')
        return -1;
    if (number < min || number > max)
        return -1;

    *value = (int)number;
    return 0;
}

/*
 * Tworzy proces potomny i uruchamia w nim program pasażera.
 * Zwraca 0 albo -1, gdy nie udało się utworzyć procesu.
 */
static int start_passenger(void)
{
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return -1;
    }
    
    if (pid == 0) {
        execl("./bin/passenger", "passenger", NULL);
        fatal_error("execl");
    }

    return 0;
}

/* Wypisuje parametry symulacji. */
static void print_params(const Params *params)
{
    char text[100];

    snprintf(text, sizeof(text), "pasazerowie: %d, K: %d, T: %d min, VIP: %d%%",
             params->passengers, params->stairs_capacity,
             params->departure_time, params->vip_chance);
    log_message(COLOR_GREEN, ROLE_NAME, text);

    for (int i = 0; i < DIRECTIONS_COUNT; i++) {
        snprintf(text, sizeof(text),
                 "kierunek %d: P: %d, M: %d kg, S: %d, Ti: %d min", i + 1,
                 params->plane_capacity[i], params->baggage_limit[i],
                 params->planes_count[i], params->return_time[i]);
        log_message(COLOR_GREEN, ROLE_NAME, text);
    }
}

int main(int argc, char *argv[])
{
    Params params;
    int sem_id;
    int started = 0;
    int result = EXIT_SUCCESS;
    TerminalState *state;
    int shm_id;
    char text[100];

    if (argc != 2 && argc != 3) {
        fprintf(stderr, "Uzycie: %s <liczba_pasazerow> [plik_parametrow]\n", argv[0]);
        return EXIT_FAILURE;
    }

    set_default_params(&params);

    if (argc == 3 && load_params_file(argv[2], &params) == -1)
        return EXIT_FAILURE;

    if (parse_int(argv[1], 1, MAX_PASSENGERS, &params.passengers) == -1) {
        fprintf(stderr, "Blad: liczba pasazerow musi byc liczba calkowita "
                        "z zakresu 1-%d\n", MAX_PASSENGERS);
        return EXIT_FAILURE;
    }

    if (validate_params(&params) == -1)
        return EXIT_FAILURE;

    log_message(COLOR_GREEN, ROLE_NAME, "start symulacji");
    print_params(&params);

    sem_id = create_semaphores();
    set_log_semaphores(sem_id);
    log_message(COLOR_GREEN, ROLE_NAME, "utworzono semafory");

    shm_id = create_shared_memory();
    if (shm_id == -1) {
        remove_semaphores(sem_id);
        return EXIT_FAILURE;
    }

    state = attach_shared_memory(shm_id);
    if (state == NULL) {
        remove_shared_memory(shm_id);
        remove_semaphores(sem_id);
        return EXIT_FAILURE;
    }

    state->params = params;
    state->entered_passengers = 0;
    state->accepted_passengers = 0;
    state->rejected_passengers = 0;

    log_message(COLOR_GREEN, ROLE_NAME, "utworzono pamiec dzielona");

    while (started < params.passengers) {
        if (start_passenger() == -1) {
            result = EXIT_FAILURE;
            break;
        }
        started++;
    }

    /* Oczekiwanie na zakończenie uruchomionych pasażerów */
    for (int i = 0; i < started; i++) {
        if (wait(NULL) == -1) {
            perror("wait");
            result = EXIT_FAILURE;
            break;
        }
    }
    
    snprintf(text, sizeof(text), "do terminala weszlo pasazerow: %d", state->entered_passengers);
    log_message(COLOR_GREEN, ROLE_NAME, text);
    
    snprintf(text, sizeof(text), "po odprawie: %d, wycofani: %d", state->accepted_passengers, state->rejected_passengers);
    log_message(COLOR_GREEN, ROLE_NAME, text);

    detach_shared_memory(state);
    remove_shared_memory(shm_id);
    log_message(COLOR_GREEN, ROLE_NAME, "usunieto pamiec dzielona");

    set_log_semaphores(-1);
    remove_semaphores(sem_id);
    log_message(COLOR_GREEN, ROLE_NAME, "usunieto semafory");
    
    log_message(COLOR_GREEN, ROLE_NAME, "koniec symulacji");

    return result;
}
