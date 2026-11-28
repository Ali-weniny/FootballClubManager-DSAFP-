CC     = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic
SRC    = main.c player.c stack.c linkedlist.c rating.c complexity.c util.c
OUT    = football_manager

all: $(OUT)

$(OUT): $(SRC)
	$(CC) $(CFLAGS) -o $(OUT) $(SRC)

clean:
	rm -f $(OUT) $(OUT).exe
