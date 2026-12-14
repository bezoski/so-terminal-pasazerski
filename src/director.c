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

/* Tworzy proces potomny i uruchamia w nim program pasażera. */
static void start_passenger(void)
{
    pid_t pid = fork();

    if (pid == -1)
        fatal_error("fork");
    
    if (pid == 0) {
        execl("./bin/passenger", "passenger", NULL);
        fatal_error("execl");
    }
}

int main(int argc, char *argv[])
{
    int passengers;
    char text[100];

    if (argc != 2) {
        fprintf(stderr, "Uzycie: %s <liczba_pasazerow>\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (parse_int(argv[1], 1, MAX_PASSENGERS, &passengers) == -1) {
        fprintf(stderr, "Blad: liczba pasazerow musi byc liczba calkowita "
                        "z zakresu 1-%d\n", MAX_PASSENGERS);
        return EXIT_FAILURE;
    }

    log_message(COLOR_GREEN, ROLE_NAME, "start symulacji");

    snprintf(text, sizeof(text), "liczba pasazerow: %d", passengers);
    log_message(COLOR_GREEN, ROLE_NAME, text);

    for (int i = 0; i < passengers; i++)
        start_passenger();

    /* Oczekiwanie na zakończenie wszystkich pasażerów */
    for (int i = 0; i < passengers; i++) {
        if (wait(NULL) == -1)
            fatal_error("wait");
    }

    log_message(COLOR_GREEN, ROLE_NAME, "koniec symulacji");

    return 0;
}
