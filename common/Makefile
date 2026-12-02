# Makefile for common library functions
SHELL = /bin/sh

# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -std=c99 -O2
LDFLAGS = -lm

# Source and object files
SOURCES = lib_generators.c lib_stats.c
OBJECTS = lib_generators.o lib_stats.o

# Test programs
TEST_GENERATORS = test_generators
TEST_STATS = test_stats
TEST_GENERATORS_SOURCES = test_generators.c
TEST_STATS_SOURCES = test_stats.c

# Header files
HEADERS = lib_generators.h lib_stats.h

.POSIX:
.SUFFIXES:

# Default target
all: $(OBJECTS) $(TEST_GENERATORS) $(TEST_STATS)

# POSIX Standard Inference Rule for building common object files
.SUFFIXES: .c .o
.c.o:
	$(CC) $(CFLAGS) -c $< -o $@
	@echo "Object file $@ created"

# Build test programs
$(TEST_GENERATORS): $(TEST_GENERATORS_SOURCES) lib_generators.o lib_generators.h
	$(CC) $(CFLAGS) $(TEST_GENERATORS_SOURCES) lib_generators.o $(LDFLAGS) -o $@

$(TEST_STATS): $(TEST_STATS_SOURCES) lib_stats.o
	$(CC) $(CFLAGS) $(TEST_STATS_SOURCES) lib_stats.o $(LDFLAGS) -o $@

# POSIX-compliant Debug build (removes -O2, adds -O0 and debug flags)
debug:
	$(MAKE) clean
	$(MAKE) all CFLAGS="-Wall -Wextra -std=c99 -O0 -g -DDEBUG"

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TEST_GENERATORS) $(TEST_STATS)

# Clean everything including backup files
distclean: clean
	rm -f *~ *.bak

# Test the libraries with explicit return status checking
test: $(TEST_GENERATORS) $(TEST_STATS)
	@echo "Running $(TEST_GENERATORS)..."
	@./$(TEST_GENERATORS) && echo "$(TEST_GENERATORS) PASSED" || { echo "$(TEST_GENERATORS) FAILED"; exit 1; }
	@echo ""
	@echo "Running $(TEST_STATS)..."
	@./$(TEST_STATS) && echo "$(TEST_STATS) PASSED" || { echo "$(TEST_STATS) FAILED"; exit 1; }

test-generators: $(TEST_GENERATORS)
	@./$(TEST_GENERATORS) && echo "$(TEST_GENERATORS) PASSED" || { echo "$(TEST_GENERATORS) FAILED"; exit 1; }

test-stats: $(TEST_STATS)
	@./$(TEST_STATS) && echo "$(TEST_STATS) PASSED" || { echo "$(TEST_STATS) FAILED"; exit 1; }

# Check code style with clang-format (if available)
format-check:
	@if command -v clang-format >/dev/null 2>&1; then \
		echo "Checking code format..."; \
		clang-format --dry-run --Werror $(SOURCES) $(HEADERS) $(TEST_GENERATORS_SOURCES) $(TEST_STATS_SOURCES); \
		echo "Code format check passed"; \
	else \
		echo "clang-format not available, skipping format check"; \
	fi

# Format code with clang-format
format:
	@if command -v clang-format >/dev/null 2>&1; then \
		echo "Formatting code..."; \
		clang-format -i $(SOURCES) $(HEADERS) $(TEST_GENERATORS_SOURCES) $(TEST_STATS_SOURCES); \
		echo "Code formatting complete"; \
	else \
		echo "clang-format not available, cannot format code"; \
	fi

# Show library information
info:
	@echo "Common libraries: lib_generators, lib_stats"
	@echo "Object files: $(OBJECTS)"
	@echo "Sources: $(SOURCES)"
	@echo "Headers: $(HEADERS)"
	@echo "Test programs: $(TEST_GENERATORS), $(TEST_STATS)"
	@echo "Compiler: $(CC)"
	@echo "Flags: $(CFLAGS)"

# Help
help:
	@echo "Available targets:"
	@echo "  all          - Build object files and test programs (default)"
	@echo "  lib_generators.o - Build lib_generators object file only"
	@echo "  lib_stats.o  - Build lib_stats object file only"
	@echo "  $(TEST_GENERATORS)    - Build generators test program only"
	@echo "  $(TEST_STATS)      - Build stats test program only"
	@echo "  test         - Run all tests"
	@echo "  test-generators - Run lib_generators tests only"
	@echo "  test-stats   - Run lib_stats tests only"
	@echo "  clean        - Remove build artifacts"
	@echo "  distclean    - Remove all generated files"
	@echo "  debug        - Build with debug symbols"
	@echo "  format-check - Check code formatting"
	@echo "  format       - Format code with clang-format"
	@echo "  info         - Show build information"
	@echo "  help         - Show this help"

.PHONY: all debug test test-verbose help