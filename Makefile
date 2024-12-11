CC = gcc
CFLAGS = -fPIC -I./include -Wall -Wextra -pedantic
LDFLAGS = -shared

SRC_DIR = ./src
OBJ_DIR = ./obj
BUILD_DIR = ./lib
INSTALL_DIR = /usr/local/lib
HEADER_INSTALL_DIR = /usr/local/include

TARGET = $(BUILD_DIR)/libciphers.so

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(LDFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

install: $(TARGET)
	@mkdir -p $(INSTALL_DIR)
	install -m 0755 $(TARGET) $(INSTALL_DIR)
	@mkdir -p $(HEADER_INSTALL_DIR)/ciphers
	@cp -p include/ciphers/*.h $(HEADER_INSTALL_DIR)/ciphers

uninstall:
	@rm -f $(INSTALL_DIR)/libciphers.so
	@rm -f $(HEADER_INSTALL_DIR)/ciphers

clean:
	rm -rf $(OBJ_DIR) $(BUILD_DIR)

.PHONY: all clean install uninstall
