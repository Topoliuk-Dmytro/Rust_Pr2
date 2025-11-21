# Makefile для компіляції C++ програми

CXX = g++
CXXFLAGS = -std=c++11 -O2 -Wall
TARGET = matrix_minor_cpp
SRC = main.cpp

# Для Windows з MinGW
ifeq ($(OS),Windows_NT)
	LDFLAGS = -static-libgcc -static-libstdc++
	LIBS = -lpsapi
else
	LIBS = 
	LDFLAGS = 
endif

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC) $(LIBS) $(LDFLAGS)

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: all clean

