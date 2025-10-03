#ifndef TURNMANAGER_H
#define TURNMANAGER_H

#include <vector>

// Forward declaration
class PlayerSeat;

class TurnManager {
private:
    std::vector<PlayerSeat*>* players;  // Reference to players vector
    int currentPlayerIndex;
    int startingPlayerIndex;  // Who starts each round (rotates)
    int totalPlayers;

public:
    // Constructor
    TurnManager();
    
    // Destructor
    ~TurnManager();
    
    // Set players for turn management
    void setPlayers(std::vector<PlayerSeat*>* playersList);
    
    // Turn management
    void nextTurn();
    void resetTurn();                    // Reset to current starting player
    void setTurnIndex(int index);
    void setStartingPlayer(int index);   // Set who starts (from preGame)
    void rotateStartingPlayer();         // Move to next starting player for new round
    
    // Getters
    PlayerSeat* getCurrentPlayer() const;
    int getCurrentIndex() const;
    int getStartingPlayerIndex() const;
    int getTotalPlayers() const;
};

#endif
