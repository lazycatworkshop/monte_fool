.POSIX:
.SUFFIXES:

SHELL = /bin/sh

# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -std=c99 -O2 -I../../common
LDFLAGS = -lm

# Target executable
TARGET = russian_roulette

# Source files
SOURCES = russian_roulette.c ../../common/lib_generators.c
COMMON_OBJ = ../../common/lib_generators.o

# Default target
all: $(TARGET)

$(TARGET): russian_roulette.c $(COMMON_OBJ)
	$(CC) $(CFLAGS) russian_roulette.c $(COMMON_OBJ) $(LDFLAGS) -o $(TARGET)

$(COMMON_OBJ): ../../common/lib_generators.c
	$(CC) -c $(CFLAGS) ../../common/lib_generators.c $(LDFLAGS) -o $(COMMON_OBJ)

# Clean build artifacts
clean:
	rm -f $(TARGET)

# Debug build (POSIX compliant alternative to target-specific variables)
debug:
	$(MAKE) CFLAGS="-Wall -Wextra -std=c99 -O0 -g -DDEBUG -I../../common" clean all

# Test the program using the external script
test: $(TARGET)
	@sh ./run_tests.sh

# Help
help:
	@echo "Available targets:"
	@echo "  all          - Build russian_roulette (default)"
	@echo "  clean        - Remove executable"
	@echo "  debug        - Build with debug symbols"
	@echo "  test         - Run automated tests with pass/fail checking"
	@echo "  help         - Show this help"

.PHONY: all clean debug test help
