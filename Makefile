# ============================================================
# Makefile for IF2110 Tubes 2025
# Compile all .c files inside src/ recursively EXCEPT drivers
# ============================================================

TARGET      := bin/main
SRC_DIR     := src
BUILD_DIR   := build

# collect all .c files recursively except driver/test files
SRC_FILES   := $(shell find $(SRC_DIR) -type f -name "*.c" ! -name "*driver*.c" ! -name "*test*.c")
OBJ_FILES   := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRC_FILES))

CC          := gcc
CFLAGS      := -Wall -Wextra -Isrc -Isrc/header -g

.PHONY: all run clean clean-bin clean-all debug

all: $(TARGET)

$(TARGET): $(OBJ_FILES)
	@mkdir -p $(dir $@)
	$(CC) $(OBJ_FILES) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

debug: CFLAGS += -DDEBUG
debug: all

run: all
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)

clean-bin:
	rm -rf bin

clean-all: clean clean-bin
