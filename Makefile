# Compiler
CXX = g++

# Base compiler flags
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Debug-specific flags (adds macro)
DEBUG_FLAGS = -DDEBUG

# Output binaries
TARGET = main
DEBUG_TARGET = main_debug

# Source files
SRC = main.cc

# Default build target
all: $(TARGET) $(DEBUG_TARGET)

# Release build
$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

# Debug build (same as release but with DEBUG macro)
$(DEBUG_TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) -o $(DEBUG_TARGET) $(SRC)

# Clean build artifacts
clean:
	rm -f $(TARGET) $(DEBUG_TARGET)