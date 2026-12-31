/*
 * semaphores.h
 *
 * Zestaw semaforów używany przez procesy symulacji.
 */

#ifndef SEMAPHORES_H
#define SEMAPHORES_H

/* Numery semaforów w zestawie */
#define SEM_MUTEX  0 /* ochrona wspólnych danych */
#define SEM_LOG    1 /* wypisywanie komunikatów */
#define SEM_COUNT  2 /* liczba semaforów w zestawie */

/* Tworzy zestaw semaforów i zwraca jego identyfikator. */
int create_semaphores(void);

/* Otwiera istniejący zestaw semaforów i zwraca jego identyfikator. */
int open_semaphores(void);

/* Zajmuje semafor; gdy jest zajęty, proces czeka. */
void lock_semaphore(int sem_id, int sem_num);

/* Zwalnia semafor. */
void unlock_semaphore(int sem_id, int sem_num);

/* Usuwa zestaw semaforów. */
void remove_semaphores(int sem_id);

#endif