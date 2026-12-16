/*
 * params.c
 *
 * Parametry symulacji.
 */

#include "params.h"

void set_default_params(Params *params)
{
    Params defaults = {
        .passengers = 100,
        .plane_capacity = {20, 15, 25, 30, 30},
        .baggage_limit = {10, 8, 10, 12, 12},
        .planes_count = {2, 2, 2, 1, 1},
        .return_time = {60, 90, 120, 180, 240},
        .stairs_capacity = 8,
        .departure_time = 30,
        .vip_chance = 5
    };

    *params = defaults;
}