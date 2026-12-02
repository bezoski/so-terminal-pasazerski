# Makefile – kompilacja programów symulacji terminala pasażerskiego
#   make        – kompilacja wszystkich programów do katalogu bin/
#   make clean  – usunięcie skompilowanych programów

# Kompilator i opcje kompilacji
CC     = gcc
CFLAGS = -Wall -Wextra -std=gnu11 -Iinclude

# Programy symulacji
PROGRAMY = bin/dyrektor

all: $(PROGRAMY)

# Kompilacja programu bin/X z pliku src/X.c
bin/%: src/%.c include/wspolne.h | bin
	$(CC) $(CFLAGS) -o $@ $<

bin:
	mkdir -p bin

clean:
	rm -rf bin

.PHONY: all clean