#include "Table.h"
#include <iostream>

// Constructor - initializes all grid positions to nullptr
Table::Table() {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            grid[row][col] = nullptr;
        }
    }
}

// Destructor - cleans up any allocated objects
Table::~Table() {
    clearGrid();
}

// Get the object at a specific position
GridObject* Table::getObject(int row, int col) const {
    if (isValidPosition(row, col)) {
        return grid[row][col];
    }
    return nullptr;
}

// Set an object at a specific position
void Table::setObject(int row, int col, GridObject* obj) {
    if (isValidPosition(row, col)) {
        grid[row][col] = obj;
    }
}

// Check if a position is valid (within 3x3 bounds)
bool Table::isValidPosition(int row, int col) const {
    return (row >= 0 && row < 3 && col >= 0 && col < 3);
}

// Clear all objects from the grid
void Table::clearGrid() {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            grid[row][col] = nullptr;
        }
    }
}

// Display the current state of the grid
void Table::displayGrid() const {
    std::cout << "\n=== Table Grid (3x3) ===" << std::endl;
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (grid[row][col] != nullptr) {
                std::cout << "[X] ";
            } else {
                std::cout << "[ ] ";
            }
        }
        std::cout << std::endl;
    }
    std::cout << "======================\n" << std::endl;
}
