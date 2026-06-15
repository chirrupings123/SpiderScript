CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude
TARGET = spiderscript
SRC = src/main.c src/lexer.c src/token.c
.PHONY: all clean run
all: $(TARGET)
$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)
clean:
	rm -f $(TARGET)
run: all
	./$(TARGET) examples/hello.web
