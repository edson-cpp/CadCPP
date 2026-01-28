# Project name
TARGET = RegCPP

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++23 -g -fdiagnostics-color=always -Iinclude
LDFLAGS = -lsqlite3

# Find all .cpp files recursively
SRC = $(shell find . -name '*.cpp')

# Object files (same as source but with .o)
OBJ = $(SRC:.cpp=.o)

# Default rule
all: $(TARGET)

# Linking
$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(LDFLAGS)

# Compilation rule
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean up
clean:
	rm -f $(OBJ) $(TARGET)
