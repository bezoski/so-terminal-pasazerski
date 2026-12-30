# Makefile – kompilacja programów symulacji terminala pasażerskiego
#   make        – kompilacja wszystkich programów do katalogu bin/
#   make clean  – usunięcie skompilowanych programów

# Kompilator i opcje kompilacji
CC     = gcc
CFLAGS = -Wall -Wextra -std=gnu11 -Iinclude

# Programy symulacji
PROGRAMS = bin/director bin/passenger

# Moduły wspólne dołączane do każdego programu
COMMON_SRC = src/errors.c src/log.c src/params.c src/semaphores.c \
             src/shared_memory.c
HEADERS    = $(wildcard include/*.h)

all: $(PROGRAMS)

# Kompilacja programu bin/X z pliku src/X.c
bin/%: src/%.c $(COMMON_SRC) $(HEADERS) | bin
	$(CC) $(CFLAGS) -o $@ $< $(COMMON_SRC)

bin:
	mkdir -p bin

clean:
	rm -rf bin

.PHONY: all clean