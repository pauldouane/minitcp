CC      = clang
CFLAGS  = -std=c17 -Wall -Wextra -Wpedantic -Werror
CFLAGS += -fsanitize=address,undefined
CFLAGS += -g

SRC_DIR   = src
TEST_DIR  = tests
BUILD_DIR = build

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))

TARGET = $(BUILD_DIR)/minitcp

.PHONY: all clean test

all: $(BUILD_DIR) $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

test: $(BUILD_DIR)
	$(CC) $(CFLAGS) tests/test_ip.c src/ip.c -o $(BUILD_DIR)/test_ip
	./$(BUILD_DIR)/test_ip
	$(CC) $(CFLAGS) tests/test_minitcp.c src/minitcp.c -o $(BUILD_DIR)/test_minitcp
	./$(BUILD_DIR)/test_minitcp
