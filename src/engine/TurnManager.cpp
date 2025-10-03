#include "TurnManager.h"
#include "../core/PlayerSeat.h"
#include <iostream>

// Constructor
TurnManager::TurnManager() {
    players = nullptr;
    currentPlayerIndex = 0;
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
}

// Move to next player's turn
void TurnManager::nextTurn() {
    if (totalPlayers > 0) {
        currentPlayerIndex = (currentPlayerIndex + 1) % totalPlayers;
    }
}

// Reset turn to first player
void TurnManager::resetTurn() {
    currentPlayerIndex = 0;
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

// Get total players
int TurnManager::getTotalPlayers() const {
    return totalPlayers;
}
