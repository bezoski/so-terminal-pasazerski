/*
 * params.c
 *
 * Parametry symulacji.
 */

#include <stdio.h>
#include <string.h>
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

/* Wczytuje jedną liczbę stojącą po nazwie parametru */
static int read_one(const char *line, int *value)
{
    char extra;

    if (sscanf(line, "%*s %d %c", value, &extra) != 1)
        return -1;
    return 0;
}

/* Wczytuje 5 liczb (po jednej dla każdego kierunku) stojących po nazwie. */
static int read_five(const char *line, int values[])
{
    char extra;

    if (sscanf(line, "%*s %d %d %d %d %d %c", &values[0], &values[1],
               &values[2], &values[3], &values[4], &extra) != 5)
        return -1;
    return 0;
}

/*
 * Przetwarza jedną linię pliku. Puste linie i linie zaczynające się
 * od # są pomijane. Zwraca 0 albo -1 przy błędnej linii.
 */
static int parse_line(const char *line, Params *params)
{
    char name[10];
    
    if (sscanf(line, "%9s", name) != 1 || name[0] == '#')
        return 0;

    if (strcmp(name, "P") == 0)
        return read_five(line, params->plane_capacity);
    if (strcmp(name, "M") == 0)
        return read_five(line, params->baggage_limit);
    if (strcmp(name, "S") == 0)
        return read_five(line, params->planes_count);
    if (strcmp(name, "Ti") == 0)
        return read_five(line, params->return_time);
    if (strcmp(name, "K") == 0)
        return read_one(line, &params->stairs_capacity);
    if (strcmp(name, "T") == 0)
        return read_one(line, &params->departure_time);
    if (strcmp(name, "VIP") == 0)
        return read_one(line, &params->vip_chance);

    return -1;
}

int load_params_file(const char *path, Params *params)
{
    FILE *file;
    char line[200];
    int line_number = 0;
    int result = 0;

    file = fopen(path, "r");
    if (file == NULL) {
        perror(path);
        return -1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        line_number++;
        if (parse_line(line, params) == -1) {
            fprintf(stderr, "Blad w pliku %s, linia %d: %s",
                    path, line_number, line);
            result = -1;
            break;
        }
    }

    fclose(file);
    return result;
}