CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11

TARGET  = atoi_test

$(TARGET): atoi.c atoi_test.c atoi.h
	$(CC) $(CFLAGS) atoi.c atoi_test.c -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: test clean
