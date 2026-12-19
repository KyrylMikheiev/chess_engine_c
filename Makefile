# -------------------------- #
# Fachhochschule Wedel       #
# Makefile                   #
# -------------------------- #

# Source codes
SOURCE = main.c pawn.c utils.c

# Target name
BINARY = main

# Bats Device Under Test
DUT = $(BINARY)

# Flag that states that warnings will not lead to compilation errors
FORCE = false

# Compiler
CC = gcc

# Compiler flags
CFLAGS_BASE = -c -g -std=c11 -pedantic -Wall -Wextra -Wvla
ifeq ($(FORCE),true)
CFLAGS = $(CFLAGS_BASE)
else
CFLAGS = $(CFLAGS_BASE) -Werror
endif

# Object files
OBJECTS = $(SOURCE:.c=.o)

.PHONY: all force test doc clean help

# Create program
all: $(BINARY)

# Create program, compile without -Werror
force:
	@make all FORCE=true

# Clean the project
clean:
	@echo "  Deleting all generated files"
		rm -f $(OBJECTS) $(BINARY)
	@echo "  ... done"

# Show help
help:
	@echo "Options:"
	@echo "make all             - create program (default target)"
	@echo "make force           - compile without -Werror"
	@echo "make clean           - clean up"

# Compile a single file with a header file
%.o : %.c %.h
	@echo "  Building $@"
	$(CC) $(CFLAGS) -o $@ $<
	@echo "  ... done"

# Compile a single file without a header file
%.o : %.c
	@echo "  Building $@"
	$(CC) $(CFLAGS) -o $@ $<
	@echo "  ... done"

# Link files to an executable
$(BINARY) : $(OBJECTS)
	@echo "  Linking $@"
	$(CC) $(OBJECTS) -o $(BINARY) $(LDFLAGS)
	@echo "  ... done"
