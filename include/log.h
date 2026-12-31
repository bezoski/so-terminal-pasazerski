/*
 * log.h
 *
 * Wypisywanie komunikatów symulacji.
 */

#ifndef LOG_H
#define LOG_H

/* Kolory tekstu w terminalu */
#define COLOR_RESET     "\033[0m"
#define COLOR_RED       "\033[31m"
#define COLOR_GREEN     "\033[32m"
#define COLOR_YELLOW    "\033[33m"
#define COLOR_BLUE      "\033[34m"
#define COLOR_MAGENTA   "\033[35m"
#define COLOR_CYAN      "\033[36m"

/*
 * Wypisuje komunikat w podanym kolorze, poprzedzony nazwą roli
 * i numerem procesu.
 */
void log_message(const char *color, const char *role, const char *text);

/*
 * Ustawia zestaw semaforów chroniący wypisywanie komunikatów.
 * Wartość -1 oznacza wypisywanie bez semafora.
 */
void set_log_semaphores(int sem_id);

#endif
