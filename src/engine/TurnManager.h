#ifndef TURNMANAGER_H
#define TURNMANAGER_H

#include <vector>

// Forward declaration
class PlayerSeat;

class TurnManager {
private:
    std::vector<PlayerSeat*>* players;  // Reference to players vector
    int currentPlayerIndex;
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
    void resetTurn();
    void setTurnIndex(int index);
    
    // Getters
    PlayerSeat* getCurrentPlayer() const;
    int getCurrentIndex() const;
    int getTotalPlayers() const;
};

#endif
