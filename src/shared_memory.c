/*
 * shared_memory.c
 *
 * Pamięć dzielona ze stanem terminala.
 */

#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>

#include "common.h"
#include "shared_memory.h"

/* Wywołuje shmget() z podanymi flagami. */
static int get_shared_memory(int flags)
{
    key_t key;
    int shm_id;

    key = ftok(".", PROJECT_ID);
    if (key == -1)
    {
        perror("ftok");
        return -1;
    }

    shm_id = shmget(key, sizeof(TerminalState), flags);
    if (shm_id == -1)
        perror("shmget");

    return shm_id;
}

int create_shared_memory(void)
{
    return get_shared_memory(IPC_CREAT | IPC_EXCL | 0600);
}

int open_shared_memory(void)
{
    return get_shared_memory(0600);
}

TerminalState *attach_shared_memory(int shm_id)
{
    void *address = shmat(shm_id, NULL, 0);

    if (address == (void *)-1) {
        perror("shmat");
        return NULL;
    }

    return address;
}

void detach_shared_memory(TerminalState *state) 
{
    if (shmdt(state) == -1)
        perror("shmdt");
}

void remove_shared_memory(int shm_id)
{
    if (shmctl(shm_id, IPC_RMID, NULL) == -1)
        perror("shmctl IPC_RMID");
}