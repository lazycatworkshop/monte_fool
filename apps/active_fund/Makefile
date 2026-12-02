# Local Makefile for check_dice

SHELL = /bin/sh

CC      = cc
CFLAGS  = -O2 -DNDEBUG -std=c99 -I../../common -pthread
LDFLAGS = -lm
TARGET  = active_fund_sim

SOURCES = active_fund_sim.c ../../common/lib_generators.c
COMMON_OBJ = ../../common/lib_generators.o

.POSIX:
.SUFFIXES:

all: $(TARGET)

$(TARGET): $(TARGET).c ../../common/lib_generators.o
	$(CC) $(CFLAGS) $(TARGET).c $(COMMON_OBJ) $(LDFLAGS) -o $(TARGET)

../../common/lib_generators.o: ../../common/lib_generators.c
	cd ../../common && $(MAKE) lib_generators.o

clean:
	rm -f $(TARGET)

# POSIX doesn't support target-specific variables like 'debug: CFLAGS += ...'
# Instead, we pass variables via the command line or use a separate build step
debug:
	$(MAKE) CFLAGS="-g -O0 -std=c99 -g -DDEBUG -I../../common" clean all

test: $(TARGET)
	@sh ./run_tests.sh

help:
	@echo "Available targets:"
	@echo "  all          - Build active_fund_sim"
	@echo "  clean        - Remove executable"
	@echo "  debug        - Build with debug symbols"
	@echo "  test         - Run automated shell script tests"

.PHONY: all clean debug test help
