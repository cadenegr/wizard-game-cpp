#include "TurnManager.h"
#include "../core/PlayerSeat.h"
#include <iostream>

// Constructor
TurnManager::TurnManager() {
    players = nullptr;
    currentPlayerIndex = 0;
    startingPlayerIndex = 0;  // Default to first player
    totalPlayers = 0;
}

// Destructor
TurnManager::~TurnManager() {
    // Note: We don't delete players here - they're managed by GameEngine
}

// Set players for turn management
void TurnManager::setPlayers(std::vector<PlayerSeat*>* playersList) {
    players = playersList;
    totalPlayers = playersList->size();
    currentPlayerIndex = 0;
    startingPlayerIndex = 0;  // Default to first player
}

// Move to next player's turn
void TurnManager::nextTurn() {
    if (totalPlayers > 0) {
        currentPlayerIndex = (currentPlayerIndex + 1) % totalPlayers;
    }
}

// Reset turn to starting player
void TurnManager::resetTurn() {
    currentPlayerIndex = startingPlayerIndex;
}

// Set specific turn index
void TurnManager::setTurnIndex(int index) {
    if (index >= 0 && index < totalPlayers) {
        currentPlayerIndex = index;
    } else {
        std::cout << "Error: Invalid turn index " << index << std::endl;
    }
}

// Get current player
PlayerSeat* TurnManager::getCurrentPlayer() const {
    if (players != nullptr && currentPlayerIndex < totalPlayers) {
        return (*players)[currentPlayerIndex];
    }
    return nullptr;
}

// Get current index
int TurnManager::getCurrentIndex() const {
    return currentPlayerIndex;
}

// Get starting player index
int TurnManager::getStartingPlayerIndex() const {
    return startingPlayerIndex;
}

// Get total players
int TurnManager::getTotalPlayers() const {
    return totalPlayers;
}

// Set starting player (called from preGame)
void TurnManager::setStartingPlayer(int index) {
    if (index >= 0 && index < totalPlayers) {
        startingPlayerIndex = index;
        currentPlayerIndex = index;  // Also set as current
        std::cout << "Starting player set to index " << index << std::endl;
    } else {
        std::cout << "Error: Invalid starting player index " << index << std::endl;
    }
}

// Rotate starting player to next player for new round
void TurnManager::rotateStartingPlayer() {
    if (totalPlayers > 0) {
        startingPlayerIndex = (startingPlayerIndex + 1) % totalPlayers;
        currentPlayerIndex = startingPlayerIndex;  // Reset current to new starting player
        
        std::cout << "\n🔄 Starting player rotated to: " 
                  << (*players)[startingPlayerIndex]->getPlayerName() << std::endl;
    }
}
