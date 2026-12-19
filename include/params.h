/*
 * params.h
 *
 * Parametry symulacji.
 */

#ifndef PARAMS_H
#define PARAMS_H

#include "common.h"

/* Czasy podawane są w minutach symulacji, masa bagażu w kilogramach */
typedef struct {
    int passengers;                       /* liczba pasażerów */
    int plane_capacity[DIRECTIONS_COUNT]; /* Pi */
    int baggage_limit[DIRECTIONS_COUNT];  /* Mi */
    int planes_count[DIRECTIONS_COUNT];   /* Si */
    int return_time[DIRECTIONS_COUNT];    /* Ti */
    int stairs_capacity;                  /* K */
    int departure_time;                   /* T */
    int vip_chance;                       /* VIP, w procentach */
} Params;

/* Ustawia domyślne wartości parametrów. */
void set_default_params(Params *params);

/*
 * Wczytuje parametry z pliku i nadpisuje nimi wartości w *params.
 * Zwraca 0 albo -1, gdy pliku nie da się otworzyć lub ma błędny format.
 */
int load_params_file(const char *path, Params *params);

/*
 * Sprawdza poprawność parametrów. Przy błędzie wypisuje komunikat
 * i zwraca -1, w przeciwnym razie zwraca 0.
 */
int validate_params(const Params *params);

#endif
