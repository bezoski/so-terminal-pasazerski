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

#endif
