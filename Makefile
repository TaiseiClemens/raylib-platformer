CFLAGS = -Wall -Wextra -std=c11 -g $(shell pkg-config --cflags raylib)
LDFLAGS = $(shell pkg-config --libs raylib) -lm

game: main.c
	gcc $(CFLAGS) main.c -o game $(LDFLAGS)

run: game
	./game

clean:
	rm -f game

.PHONY: run clean
