# Local Makefile for check_dice

SHELL = /bin/sh

CC      = cc
CFLAGS  = -Wall -Wextra -std=c99 -I../../common
LDFLAGS = -lm
TARGET  = check_dice

SOURCES = check_dice.c ../../common/lib_generators.c
COMMON_OBJ = ../../common/lib_generators.o

.POSIX:
.SUFFIXES:

all: $(TARGET)

$(TARGET): check_dice.c $(COMMON_OBJ)
	$(CC) $(CFLAGS) -O2 -DNDEBUG check_dice.c $(COMMON_OBJ) $(LDFLAGS) -o $(TARGET)

$(COMMON_OBJ):
	cd ../../common && $(MAKE) lib_generators.o

clean:
	rm -f $(TARGET)

# POSIX doesn't support target-specific variables like 'debug: CFLAGS += ...'
# Instead, we pass variables via the command line or use a separate build step
debug:
	$(MAKE) CFLAGS="-Wall -Wextra -std=c99 -O0 -g -DDEBUG -I../../common" clean all

test: $(TARGET)
	@sh ./run_tests.sh

test-verbose: $(TARGET)
	@echo "Running manual verbose checks..."
	./$(TARGET) -h
	./$(TARGET) -r 100
	./$(TARGET) -r 50 -v

help:
	@echo "Available targets:"
	@echo "  all          - Build check_dice"
	@echo "  clean        - Remove executable"
	@echo "  debug        - Build with debug symbols"
	@echo "  test         - Run automated shell script tests"
	@echo "  test-verbose - Run tests with visible output"

.PHONY: all clean debug test test-verbose help
