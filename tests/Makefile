CC = gcc
CFLAGS = -I../include -Wall -Wextra -pedantic
LDFLAGS = -L../lib -lciphers -lunit-check

SRC_DIR = .
OBJ_DIR = ./obj
BUILD_DIR = .

TARGET = $(BUILD_DIR)/tests

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)
	rm -f $(TARGET)

.PHONY: all clean
