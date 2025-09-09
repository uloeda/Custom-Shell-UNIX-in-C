# Compiler and flags
CC = gcc
CFLAGS = -Wall -g

# Object files required to build the final executable
OBJS = customshell.o utility.o

# Default target: build the customshell executable
all: customshell

# Rule to build the customshell executable
customshell: $(OBJS)
	$(CC) $(CFLAGS) -o customshell $(OBJS)

# Rule to compile customshell.c into customshell.o
customshell.o: customshell.c customshell.h
	$(CC) $(CFLAGS) -c customshell.c

# Rule to compile utility.c into utility.o
utility.o: utility.c customshell.h
	$(CC) $(CFLAGS) -c utility.c

# Clean up build artifacts
clean:
	rm -f *.o customshell

