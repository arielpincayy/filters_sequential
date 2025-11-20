CC = gcc
CFLAGS = -Wall -O2 -I.
LDFLAGS = -lm

SRC = src/main.c src/utils/image.c src/filters/filters.c
OUT = ./output/main

all: $(OUT)

$(OUT): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(OUT) $(LDFLAGS)

clean:
	rm -f $(OUT)

.PHONY: all clean