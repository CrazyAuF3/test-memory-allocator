CC=gcc

CFLAGS=-Wall -Wextra -std=c11 -pedantic

TARGET=test

OBJS=test.o allocator.o heap.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(TARGET) $(OBJS)