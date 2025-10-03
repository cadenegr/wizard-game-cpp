# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

# Directories
SRC_CORE = src/core
SRC_ENGINE = src/engine
SRC_INPUT = src/input

# Source files
CORE_SOURCES = $(wildcard $(SRC_CORE)/*.cpp)
ENGINE_SOURCES = $(wildcard $(SRC_ENGINE)/*.cpp)
INPUT_SOURCES = $(wildcard $(SRC_INPUT)/*.cpp)
MAIN_SOURCE = main.cpp

ALL_SOURCES = $(CORE_SOURCES) $(ENGINE_SOURCES) $(INPUT_SOURCES) $(MAIN_SOURCE)

# Object files
CORE_OBJECTS = $(CORE_SOURCES:.cpp=.o)
ENGINE_OBJECTS = $(ENGINE_SOURCES:.cpp=.o)
INPUT_OBJECTS = $(INPUT_SOURCES:.cpp=.o)
MAIN_OBJECT = $(MAIN_SOURCE:.cpp=.o)

ALL_OBJECTS = $(CORE_OBJECTS) $(ENGINE_OBJECTS) $(INPUT_OBJECTS) $(MAIN_OBJECT)

# Output executable
TARGET = wizard_game

# Default target
all: $(TARGET)

# Link all objects into executable
$(TARGET): $(ALL_OBJECTS)
	@echo "Linking $(TARGET)..."
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "Build complete! Run with: ./$(TARGET)"

# Compile source files to object files
%.o: %.cpp
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	@echo "Cleaning build files..."
	rm -f $(ALL_OBJECTS) $(TARGET)
	@echo "Clean complete!"

# Run the game
run: $(TARGET)
	./$(TARGET)

# Rebuild everything
rebuild: clean all

# Display help
help:
	@echo "Wizard Card Game - Makefile Commands:"
	@echo "  make           - Build the game"
	@echo "  make clean     - Remove build files"
	@echo "  make run       - Build and run the game"
	@echo "  make rebuild   - Clean and rebuild"
	@echo "  make help      - Display this help message"

.PHONY: all clean run rebuild help
