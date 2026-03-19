# Makefile for Emergency Response Centre

CC = gcc
CFLAGS = -Wall -Wextra -g
OBJ = main.o process.o scheduler.o memory.o resource.o logger.o
EXEC = emergency_response_centre

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o $(EXEC) system_log.txt
