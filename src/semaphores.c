/*
 * semaphores.c
 *
 * Zestaw semaforów używany przez procesy symulacji.
 */

#include <errno.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/types.h>

#include "errors.h"
#include "semaphores.h"
#include "common.h"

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

    if (semctl(sem_id, SEM_LOG, SETVAL, 1) == -1)
        fatal_error("semctl SETVAL");

    return sem_id;
}

int open_semaphores(void)
{
    key_t key;
    int sem_id;

    key = ftok(".", PROJECT_ID);
    if (key == -1)
        fatal_error("ftok");
    
    sem_id = semget(key, SEM_COUNT, 0600);
    if (sem_id == -1)
        fatal_error("semget");

    return sem_id;
}

/* Zmienia wartość semafora o podaną liczbę. */
static void change_semaphore(int sem_id, int sem_num, int change)
{
    struct sembuf operation;

    operation.sem_num = sem_num;
    operation.sem_op = change;
    operation.sem_flg = 0;

    /* Ponowienie operacji przerwanej przez sygnał */
    while (semop(sem_id, &operation, 1) == -1) {
        if (errno != EINTR)
            fatal_error("semop");
    }
}

void lock_semaphore(int sem_id, int sem_num)
{
    change_semaphore(sem_id, sem_num, -1);
}

void unlock_semaphore(int sem_id, int sem_num)
{
    change_semaphore(sem_id, sem_num, 1);
}

void remove_semaphores(int sem_id)
{
    if (semctl(sem_id, 0, IPC_RMID) == -1)
        fatal_error("semctl IPC_RMID");
}