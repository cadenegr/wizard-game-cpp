#ifndef MOVE_H
#define MOVE_H

#include <utility> // for std::pair
#include <string>

// Forward declarations
class PlayerSeat;
class CenterTable;

class Move {
private:
    int errorCount;  // Track number of invalid inputs
    
    // Helper method to get valid input from user
    int getPlayerInput(int maxChoice);
    
public:
    // Constructor
    Move();
    
    // Destructor
    ~Move();
    
    // Main method to execute a move
    // Displays player's hand, gets choice, removes card from hand, adds to center table
    // Only executes if player's turn is true
    bool executeMove(PlayerSeat* player, CenterTable* table);
    
    // Get card choice from player (with error handling)
    // Returns the index (0-based) of the chosen card
    // After 3 errors, automatically chooses first card (index 0)
    int getCardChoice(PlayerSeat* player);
    
    // Get trick prediction from player (with error handling)
    // Returns the predicted number of tricks (0 to maxTricks)
    // After 3 errors, defaults to 0
    int getTrickPrediction(PlayerSeat* player, int maxTricks);
    
    // Reset error count
    void resetErrors();
    
    // Get current error count
    int getErrorCount() const;
};

#endif // MOVE_H
