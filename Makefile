CC        = gcc
CFLAGS    = -Wall -Wextra
LDLIBS    = -lncurses

SRC_DIR    = src
BUILD_DIR  = build
SRC_BUILD  = $(BUILD_DIR)/src
TEST_BUILD = $(BUILD_DIR)/test

MAIN_SRCS  = $(SRC_BUILD)/main.o  $(SRC_BUILD)/fm.o

all: $(BUILD_DIR)/file_manager

$(BUILD_DIR)/file_manager: $(MAIN_SRCS)
	$(CC) $^ -o $@ $(LDLIBS)

$(SRC_BUILD)/main.o: $(SRC_DIR)/main.c $(SRC_DIR)/fm.h
	mkdir -p $(SRC_BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(SRC_BUILD)/fm.o: $(SRC_DIR)/fm.c $(SRC_DIR)/fm.h
	mkdir -p $(SRC_BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

TEST_SRCS   = tests/test_main.c
TEST_BIN    = $(TEST_BUILD)/test_main

test: $(TEST_BIN)
	@echo "Running FileManager tests..."
	$(TEST_BIN)

$(TEST_BIN): $(TEST_SRCS) $(SRC_DIR)/fm.c $(SRC_DIR)/fm.h
	mkdir -p $(TEST_BUILD)
	$(CC) $(CFLAGS) -I $(SRC_DIR) -o $@ $^ \
		-lcheck -lsubunit -lncurses -pthread -lm

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all test clean
