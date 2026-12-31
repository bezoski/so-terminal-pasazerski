/*
 * log.c
 *
 * Wypisywanie komunikatów symulacji.
 */

#include <stdio.h>
#include <unistd.h>

#include "log.h"
#include "semaphores.h"

/* Maksymalna długość jednej linii komunikatu */
#define LOG_BUFFER_SIZE 512

/* Zestaw semaforów; -1, gdy nie został ustawiony */
static int log_sem_id = -1;

void set_log_semaphores(int sem_id)
{
    log_sem_id = sem_id;
}

void log_message(const char *color, const char *role, const char *text)
{
    char line[LOG_BUFFER_SIZE];
    int length;

    length = snprintf(line, sizeof(line), "%s[%s %d] %s%s\n",
                      color, role, (int)getpid(), text, COLOR_RESET);
    if (length >= (int)sizeof(line))
        length = sizeof(line) - 1;

    /* Semafor zapobiega mieszaniu się komunikatów różnych procesów */
    if (log_sem_id != -1)
        lock_semaphore(log_sem_id, SEM_LOG);

    if (write(STDOUT_FILENO, line, length) == -1)
        perror("write");

    if (log_sem_id != -1)
        unlock_semaphore(log_sem_id, SEM_LOG);
}

