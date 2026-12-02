.POSIX:
.SUFFIXES:

SHELL = /bin/sh

# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -std=c99 -O2

all: get_stats print_histogram moving_total csv_viewer

debug:
	$(MAKE) CFLAGS="-Wall -Wextra -std=c99 -g -O0" clean all

get_stats: get_stats.c ../../common/lib_stats.o
	$(CC) $(CFLAGS) get_stats.c ../../common/lib_stats.o -o get_stats -lm

print_histogram: print_histogram.c
	$(CC) $(CFLAGS) print_histogram.c -o print_histogram

moving_total: moving_total.c
	$(CC) $(CFLAGS) moving_total.c -o moving_total

csv_viewer: csv_viewer.c
	$(CC) $(CFLAGS) csv_viewer.c -o csv_viewer

../../common/lib_stats.o: ../../common/lib_stats.c
	$(CC) -c $(CFLAGS) ../../common/lib_stats.c -o ../../common/lib_stats.o -lm

test: get_stats print_histogram moving_total csv_viewer
	$(SHELL) ./run_tests.sh

clean:
	rm -f get_stats print_histogram moving_total csv_viewer

.PHONY: all debug test clean
