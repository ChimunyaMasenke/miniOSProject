# Makefile for Emergency Response Centre

CC = gcc
CFLAGS = -Wall -Wextra -g
OBJ = main.o process.o scheduler.o memory.o resource.o logger.o file_manager.o
EXEC = emergency_response_centre

CXX = g++
CXXFLAGS = $(shell fltk-config --cxxflags) -Wall -Wextra -g -std=c++11
LDFLAGS = $(shell fltk-config --ldflags)
GUI_EXEC = minios_gui
GUI_OBJ = process.o scheduler.o memory.o resource.o logger.o file_manager.o gui_main.o

all: $(EXEC) $(GUI_EXEC)

$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

$(GUI_EXEC): $(GUI_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f *.o $(EXEC) $(GUI_EXEC) system_log.txt
