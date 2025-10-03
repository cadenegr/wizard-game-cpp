#ifndef ROUND_H
#define ROUND_H

class Round {
private:
    int numberRounds;    // Total rounds in the game (10-20)
    int numberSeats;     // Number of players (3-6)
    int currentRound;    // Current round number (starts at 1)
    bool gameEnd;        // True when game is over
    
    // Helper method to calculate numberRounds based on numberSeats
    void calculateNumberRounds();
    
public:
    // Constructors
    Round();                    // Default constructor (numberSeats = 0)
    Round(int seats);           // Constructor with number of seats
    
    // Destructor
    ~Round();
    
    // Advance to the next round
    void nextRound();
    
    // Getters
    int getNumberRounds() const;
    int getNumberSeats() const;
    int getCurrentRound() const;
    bool isGameEnd() const;
    
    // Setters
    void setNumberSeats(int seats);
    
    // Reset the game to round 1
    void resetGame();
    
    // Display round information
    void displayRoundInfo() const;
    
    // Check if a specific round number is valid
    bool isValidRound(int round) const;
};

#endif // ROUND_H
