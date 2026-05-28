CC=gcc
CFLAGS=-Wall -Wextra -O2 -Iinclude
LDFLAGS=-pthread -lrt

SRC=src/main.c src/config.c src/file_processor.c src/benchmark.c src/process_mode.c src/shared_memory_mode.c src/message_queue_mode.c src/thread_mode.c src/hybrid_mode.c src/exec_mode.c src/barber_mode.c
TARGET=parallel_benchmark

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET) *.o src/*.o

run:
	./$(TARGET) -f data/test.txt -m sequential -p 1 -t 1

.PHONY: all clean run
