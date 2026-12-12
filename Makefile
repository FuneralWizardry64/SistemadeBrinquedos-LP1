CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -pedantic

TARGET := sistema
SOURCES := main.c func.c
OBJECTS := $(SOURCES:.c=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

main.o: main.c func.h
	$(CC) $(CFLAGS) -c main.c -o main.o

func.o: func.c func.h
	$(CC) $(CFLAGS) -c func.c -o func.o

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET)
