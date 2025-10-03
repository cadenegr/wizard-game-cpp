#ifndef TABLE_H
#define TABLE_H

// Forward declaration for future classes that will occupy grid slots
class GridObject;

class Table {
private:
    // 3x3 grid to hold future game objects
    GridObject* grid[3][3];
    
public:
    // Constructor
    Table();
    
    // Destructor
    ~Table();
    
    // Getters and setters for grid positions
    GridObject* getObject(int row, int col) const;
    void setObject(int row, int col, GridObject* obj);
    
    // Utility methods
    bool isValidPosition(int row, int col) const;
    void clearGrid();
    void displayGrid() const;
};

#endif // TABLE_H
