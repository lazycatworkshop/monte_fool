# Makefile for monte_dentist
SHELL = /bin/sh

# Compiler and flags
CC     = cc
CFLAGS = -Wall -Wextra -std=c99 -I../../common
LDFLAGS = -lm

# Target executable
TARGET = monte_dentist


COMMON_DIR = ../../common
COMMON_OBJ = $(COMMON_DIR)/lib_generators.o

.POSIX:
.SUFFIXES:

# Default target
all: $(TARGET)

$(TARGET): monte_dentist.c $(COMMON_OBJ)
	$(CC) $(CFLAGS) -O2 -DNODEBUG monte_dentist.c $(COMMON_OBJ) $(LDFLAGS) -o $(TARGET)

$(COMMON_OBJ):
	$(MAKE) -C $(COMMON_DIR) lib_generators.o

# Clean build artifacts
clean:
	rm -f $(TARGET)

# Debug build - POSIX standard way using macro overriding via a prerequisite trick
debug:
	$(MAKE) CFLAGS="-Wall -Wextra -std=c99 -O0 -g -DDEBUG -I../../common" clean all

# Test the program using the external POSIX shell script
test: $(TARGET)
	@sh ./run_tests.sh

# Test with output (for debugging)
test-verbose: $(TARGET)
	# @sh run_tests.sh ./$(TARGET) --verbose
	./$(TARGET)

# Demo run
demo: $(TARGET)
	@echo "Running demo with default parameters..."
	./$(TARGET)

# Help
help:
	@echo "Available targets:"
	@echo "  all          - Build monte_dentist (default)"
	@echo "  clean        - Remove executable"
	@echo "  debug        - Build with debug symbols"
	@echo "  test         - Run automated tests with pass/fail checking"
	@echo "  test-verbose - Run tests showing full output"
	@echo "  demo         - Run a demo with default parameters"
	@echo "  help         - Show this help"

.PHONY: all clean debug test test-verbose demo help
