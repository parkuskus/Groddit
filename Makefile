# ============================================================
# Makefile for IF2110 Tubes 2025
# Compile all .c files inside src/ recursively
# ============================================================

TARGET      := bin/main
SRC_DIR     := src
BUILD_DIR   := build

# collect all .c files recursively
SRC_FILES   := $(shell find $(SRC_DIR) -type f -name "*.c")
OBJ_FILES   := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRC_FILES))

# Compiler settings
CC          := gcc
CFLAGS      := -Wall -Wextra -Isrc -Isrc/header -g

# Phony
.PHONY: all run clean clean-bin clean-all debug

# Default
all: $(TARGET)

# Build executable
$(TARGET): $(OBJ_FILES)
	@mkdir -p $(dir $@)
	$(CC) $(OBJ_FILES) -o $@

# Compile .c → .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@
			
# Debug mode
debug: CFLAGS += -DDEBUG
debug: all

# Run program
run: all
	./$(TARGET)

# Clean only build files
clean:
	rm -rf $(BUILD_DIR)

# Clean binary folder
clean-bin:
	rm -rf bin

# Clean everything
clean-all: clean clean-bin
