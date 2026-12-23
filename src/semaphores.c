/*
 * semaphores.c
 *
 * Zestaw semaforów używany przez procesy symulacji.
 */

#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/types.h>

#include "errors.h"
#include "semaphores.h"

/* Znak identyfikujący projekt w funkcji ftok() */
#define PROJECT_ID 'T'

int create_semaphores(void)
{
    key_t key;
    int sem_id;

    key = ftok(".", PROJECT_ID);
    if (key == -1)
        fatal_error("ftok");

    sem_id = semget(key, SEM_COUNT, IPC_CREAT | IPC_EXCL | 0600);
    if (sem_id == -1)
        fatal_error("semget");
        
    if (semctl(sem_id, SEM_MUTEX, SETVAL, 1) == -1)
        fatal_error("semctl SETVAL");

    return sem_id;
}

void remove_semaphores(int sem_id)
{
    if (semctl(sem_id, 0, IPC_RMID) == -1)
        fatal_error("semctl IPC_RMID");
}