.POSIX:
.SUFFIXES:

# Explicitly set the shell to the POSIX standard shell
SHELL = /bin/sh

CC = cc
CFLAGS = -Wall -Wextra -std=c99 -O2
LDFLAGS = -lm -lpthread

all: slot_1 slot_1_audit

debug:
	$(MAKE) CFLAGS="-Wall -Wextra -std=c99 -O0 -g -DDEBUG -I../../common" clean all

slot_1: slot_1.c slot_1_common.c ../../common/lib_generators.o
	$(CC) $(CFLAGS) slot_1.c slot_1_common.c ../../common/lib_generators.o -o slot_1 $(LDFLAGS)

slot_1_audit: slot_1_audit.c slot_1_common.c ../../common/lib_generators.o
	$(CC) $(CFLAGS) slot_1_audit.c slot_1_common.c ../../common/lib_generators.o -o slot_1_audit $(LDFLAGS)

../../common/lib_generators.o:
	cd ../../common && $(MAKE) lib_generators.o

# Accommodate calling from top-level
test:
	@echo "slot_1: No tests for now."

clean:
	rm -f slot_1 slot_1_audit

.PHONY: all debug test clean