CC      = clang
CFLAGS  = -std=c17 -Wall -Wextra -Wpedantic -Werror
CFLAGS += -fsanitize=address,undefined
CFLAGS += -g

SRC_DIR   = src
BUILD_DIR = build

COMMON_OBJS = $(BUILD_DIR)/ip.o $(BUILD_DIR)/minitcp.o $(BUILD_DIR)/utun.o $(BUILD_DIR)/checksum.o

.PHONY: all clean test

all: $(BUILD_DIR) $(BUILD_DIR)/receiver $(BUILD_DIR)/sender

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/receiver: $(COMMON_OBJS) $(BUILD_DIR)/receiver.o
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD_DIR)/sender: $(COMMON_OBJS) $(BUILD_DIR)/sender.o
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -rf $(BUILD_DIR)

test: $(BUILD_DIR)
	$(CC) $(CFLAGS) tests/test_ip.c src/ip.c -o $(BUILD_DIR)/test_ip
	./$(BUILD_DIR)/test_ip
	$(CC) $(CFLAGS) tests/test_minitcp.c src/minitcp.c -o $(BUILD_DIR)/test_minitcp
	./$(BUILD_DIR)/test_minitcp
