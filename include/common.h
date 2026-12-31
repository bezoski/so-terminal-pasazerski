/*
 * common.h
 *
 * Wspólne stałe używane przez wszystkie programy symulacji
 * terminala pasażerskiego (temat 17).
 */

#ifndef COMMON_H
#define COMMON_H

#define DIRECTIONS_COUNT     5 /* 5 destynacji */
#define SCHENGEN_DIRECTIONS  3 /* 3 w strefie Schengen, 2 poza */
#define SECURITY_STATIONS    3 /* stanowiska kontroli bezpieczeństwa */
#define MAX_PER_STATION      2 /* maks. 2 osoby tej samej płci */
#define MAX_LET_PASS         3 /* pasażer przepuszcza maks. 3 osoby */
#define TERMINAL_ENTRANCES   2 /* przyloty: tylko 2 wejścia */
#define MAX_PASSENGERS       1000 /* górny limit liczby pasażerów */
#define MAX_PLANES           10   /* górny limit samolotów na kierunek */
#define MAX_BAGGAGE          15   /* największa losowana masa bagażu (kg) */

/* Znak identyfikujący projekt w funkcji ftok() */
#define PROJECT_ID 'T'

#endif
