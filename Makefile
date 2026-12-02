# Main Makefile for monte_fool project
.POSIX:
.SUFFIXES:

# Explicitly set the shell to the POSIX standard shell
SHELL = /bin/sh

# Subdirectories with programs
SUBDIRS = common \
            apps/check_dice \
            apps/monte_dentist \
            apps/rng_info \
            apps/russian_roulette\
            apps/sp500 \
            apps/tools \
            apps/slot_1 \
	    apps/active_fund
            
# Default target: build all subprojects
all: $(SUBDIRS)

# Recursive call to each subdirectory
$(SUBDIRS):
	$(MAKE) -C $@

# Test all subprojects
# Check for missing entries in SUBDIRS first
test:
	@missing=0; \
	for mk in common/Makefile apps/*/Makefile; do \
		dir=$$(dirname "$$mk"); \
		case " $(SUBDIRS) " in \
			*" $$dir "*) ;; \
			*) echo "Error: $$dir is not listed in SUBDIRS"; missing=1 ;; \
		esac; \
	done; \
	[ $$missing -eq 0 ] || exit 1
	@for dir in $(SUBDIRS); do \
		$(MAKE) -C $$dir test; \
	done

# Clean all subprojects
clean:
	@for dir in $(SUBDIRS); do \
		$(MAKE) -C $$dir clean; \
	done

.PHONY: all test clean $(SUBDIRS)	

