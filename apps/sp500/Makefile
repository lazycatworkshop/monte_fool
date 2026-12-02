# Makefile for S&P 500 Data Converter
SHELL = /bin/sh

CC      = cc
CFLAGS  = -Wall -Wextra -O2
LDFLAGS = -lm
PROGRAM = sp500_processor
SOURCES = sp500_processor.c
TEST_SCRIPT = ./run_tests.sh

.POSIX:
.SUFFIXES:

all: $(PROGRAM)

debug:
	$(MAKE) CFLAGS="-Wall -Wextra -std=c99 -O0 -g -DDEBUG -I../../common" clean all

$(PROGRAM): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(PROGRAM) $(LDFLAGS)

test: $(PROGRAM)
	@sh $(TEST_SCRIPT)

clean:
	rm -f $(PROGRAM)

distclean: clean
	rm -f sp500_daily_returns.csv sp500_monthly_returns.csv sp500_yearly_returns.csv

help:
	@echo "Available targets: all, test-all, clean, distclean"

# These target never exists
.PHONY: all debug test clean distclean help 

