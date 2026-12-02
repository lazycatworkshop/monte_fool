# Makefile for rng_info - POSIX Compliant
SHELL = /bin/sh

# Compiler and flags
CC = cc
BASE_CFLAGS = -Wall -Wextra -std=c99
CFLAGS = $(BASE_CFLAGS) -I../../common
LDFLAGS = -lm

# Target executable
TARGET = rng_info

# Source files
SOURCES = rng_info.c ../../common/lib_generators.c
COMMON_OBJ = ../../common/lib_generators.o

.POSIX:
.SUFFIXES:

# Default target
all: $(TARGET)

$(TARGET): rng_info.c $(COMMON_OBJ)
	$(CC) $(CFLAGS) -O2 -DNODEBUG rng_info.c $(COMMON_OBJ) $(LDFLAGS) -o $(TARGET)

$(COMMON_OBJ):
	cd ../../common && $(MAKE) lib_generators.o

# Clean build artifacts
clean:
	rm -f $(TARGET)

# Debug build (POSIX compatible alternative to target-specific variables)
debug:
	$(MAKE) CFLAGS="-Wall -Wextra -std=c99 -O0 -g -DDEBUG -I../../common" clean all

# Test the program using external shell script
test: $(TARGET)
	@sh ./run_tests.sh

# Help
help:
	@echo "Available targets:"
	@echo "  all          - Build rng_info (default)"
	@echo "  clean        - Remove executable"
	@echo "  debug        - Build with debug symbols"
	@echo "  test         - Run automated tests with pass/fail checking"
	@echo "  help         - Show this help"

.PHONY: all clean debug test help
