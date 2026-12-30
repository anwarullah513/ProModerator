CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -pedantic -Iinclude
TARGET  = process_manager
SOURCES = main.c $(wildcard src/*.c)
HEADERS = $(wildcard include/*.h)

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
