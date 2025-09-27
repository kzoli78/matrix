# Makefile for building main (Linux and Windows)

# Common settings
SOURCES = main.cpp huffman.cpp
HEADERS = matrix.h huffman.h
OBJECTS = $(SOURCES:.cpp=.o)

# Linux compiler and flags
LINUX_CXX = g++
LINUX_CXXFLAGS = -O2 -std=c++17
#-fno-fast-math -fno-associative-math -ffp-contract=off
LINUX_TARGET = main

# Windows compiler and flags (MinGW)
WIN_CXX = x86_64-w64-mingw32-g++
WIN_CXXFLAGS = -static -static-libgcc -static-libstdc++ -O2
#-fno-fast-math -fno-associative-math -ffp-contract=off
WIN_TARGET = main.exe

.PHONY: all linux win clean

all: linux

linux: clean $(LINUX_TARGET)

$(LINUX_TARGET): $(SOURCES) $(HEADERS)
	$(LINUX_CXX) $(LINUX_CXXFLAGS) $(SOURCES) -o $(LINUX_TARGET)

win: $(SOURCES) $(HEADERS)
	$(WIN_CXX) $(WIN_CXXFLAGS) $(SOURCES) -o $(WIN_TARGET)

clean:
	rm -f $(OBJECTS) $(LINUX_TARGET) $(WIN_TARGET)
