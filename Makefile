CC=gcc
CFLAGS=-Wall -Wextra -O2 -Iinclude
LDFLAGS=-pthread -lrt

SRC=src/main.c
TARGET=parallel_benchmark

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET) *.o src/*.o

run:
	./$(TARGET)

.PHONY: all clean run
