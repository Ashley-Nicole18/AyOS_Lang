
# Compiler configuration
CC = gcc
CPPFLAGS = -Iinclude
CFLAGS = -std=c11 -Wall -Wextra -Werror

# Project configuration
TARGET = os_sim
SRC_DIR = src
BUILD_DIR = build

# Automatically discover source and object files
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))

# Unit test configuration
TEST_TARGET = $(BUILD_DIR)/test_scheduler_utils

# Targets that do not represent actual files
.PHONY: all clean test

# Default build target
all: $(TARGET)

# Link object files into the executable
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)

# Create the build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compile source files into object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c include/scheduler.h | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Compile the scheduler utility unit test
$(TEST_TARGET): tests/test_scheduler_utils.c $(BUILD_DIR)/scheduler_utils.o include/scheduler.h
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_scheduler_utils.c $(BUILD_DIR)/scheduler_utils.o -o $(TEST_TARGET)

# Run the unit test
test: $(TEST_TARGET)
	./$(TEST_TARGET)

# Remove generated files
clean:
	rm -rf $(BUILD_DIR) $(TARGET)
