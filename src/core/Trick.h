#ifndef TRICK_H
#define TRICK_H

// Forward declaration for future Round class
class Round;

class Trick {
private:
    // Player's trick prediction choice (0-20, depending on round number)
    int playerChoice;
    
public:
    // Constructor
    Trick();
    
    // Destructor
    ~Trick();
    
    // Set player choice with validation based on round number
    // If choice is outside valid range, sets to default (0)
    void setPlayerChoice(int choice, int currentRound);
    
    // Get the current player choice
    int getPlayerChoice() const;
    
    // Reset choice to default
    void resetChoice();
    
    // Display current choice
    void displayChoice() const;
    
    // Helper method to check if choice is valid for given round
    bool isValidChoice(int choice, int currentRound) const;
    
    // Get the maximum allowed choice for a given round
    int getMaxChoice(int currentRound) const;
};

#endif // TRICK_H
