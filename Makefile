CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Iinclude
LDLIBS = -lm
SRC = $(wildcard src/*.c)

simpleton: $(SRC) $(wildcard include/*.h)
	$(CC) $(CFLAGS) $(SRC) -o $@ $(LDLIBS)

run: simpleton
	./simpleton

clean:
	rm -f simpleton simpleton.exe

.PHONY: run clean
