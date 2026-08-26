CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c17 -Iinclude

TARGET = fstore
SRC = src/main.c

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)