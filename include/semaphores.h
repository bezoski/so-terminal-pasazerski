/*
 * semaphores.h
 *
 * Zestaw semaforów używany przez procesy symulacji.
 */

#ifndef SEMAPHORES_H
#define SEMAPHORES_H

/* Numery semaforów w zestawie */
#define SEM_MUTEX  0 /* ochrona wspólnych danych */
#define SEM_COUNT  1 /* liczba semaforów w zestawie */

/* Tworzy zestaw semaforów i zwraca jego identyfikator. */
int create_semaphores(void);

/* Usuwa zestaw semaforów. */
void remove_semaphores(int sem_id);

#endif