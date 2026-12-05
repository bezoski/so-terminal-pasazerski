/*
 * errors.h
 *
 * Obsługa błędów wywołań systemowych.
 */

#ifndef ERRORS_H
#define ERRORS_H

/*
 * Wypisuje komunikat błędu (z numerem procesu i opisem errno)
 * i kończy proces z kodem EXIT_FAILURE.
 */
void fatal_error(const char *description);

#endif
