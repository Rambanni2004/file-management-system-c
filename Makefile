CC := gcc
CFLAGS := -Wall -Wextra -std=c11 -Iinclude
SRC := src/main.c src/records.c src/fileops.c
BIN := fms

.PHONY: all run clean

all: $(BIN)

$(BIN): $(SRC)
	$(CC) $(CFLAGS) -o $(BIN) $(SRC)

run: all
	./$(BIN)

clean:
	rm -f $(BIN)
	rm -rf data
