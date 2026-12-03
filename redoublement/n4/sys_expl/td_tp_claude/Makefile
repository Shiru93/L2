# make        : compile tous les corrigés et squelettes
# make clean  : supprime les exécutables
CC = gcc
CFLAGS = -Wall -Wvla -std=gnu99 -g -pthread
SRC = $(filter-out %/sys_utils.c,$(wildcard t[dp]*_bis/corrige/*.c t[dp]*_bis/squelettes/*.c cours/exemples/*.c))
BIN = $(SRC:.c=)
all: $(BIN)
tp10_bis/%: tp10_bis/%.c tp10_bis/squelettes/sys_utils.c
	$(CC) $(CFLAGS) -Itp10_bis/squelettes $^ -o $@
%: %.c
	$(CC) $(CFLAGS) $< -o $@ -lm
clean:
	rm -f $(BIN)
.PHONY: all clean
