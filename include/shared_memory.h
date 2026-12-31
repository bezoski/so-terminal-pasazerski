/*
 * shared_memory.h
 *
 * Pamięć dzielona ze stanem terminala.
 */

#ifndef SHARED_MEMORY_H
#define SHARED_MEMORY_H

#include "params.h"

/* Stan terminala wspólny dla wszystkich procesów */
typedef struct {
    Params params;          /* parametry symulacji */
    int entered_passengers; /* liczba pasażerów, którzy weszli do terminala */
    int accepted_passengers; /* liczba pasażerów po udanej odprawie */
    int rejected_passengers; /* liczba pasażerów ze zbyt ciężkim bagażem */
} TerminalState;

/* Tworzy pamięć dzieloną. Zwraca jej identyfikator albo -1 przy błędzie. */
int create_shared_memory(void);

/* Otwiera istniejącą pamięć dzieloną. Zwraca identyfikator albo -1. */
int open_shared_memory(void);

/* Dołącza pamięć do procesu. Zwraca jej adres albo NULL przy błędzie. */
TerminalState *attach_shared_memory(int shm_id);

/* Odłącza pamięć od procesu. */
void detach_shared_memory(TerminalState *state);

/* Usuwa pamięć dzieloną. */
void remove_shared_memory(int shm_id);

#endif