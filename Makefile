CC = gcc
CFLAGS = -Iinclude -Wall -O3 -march=native -flto
SRC = src/main.c src/random.c src/radixSort_uint32.c src/read_write.c src/heap.c

TARGET = main.exe

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)