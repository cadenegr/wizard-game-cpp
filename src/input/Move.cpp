#include "Move.h"
#include "../core/PlayerSeat.h"
#include "../core/CenterTable.h"
#include <iostream>
#include <limits>

// Constructor
Move::Move() {
    errorCount = 0;
}

// Destructor
Move::~Move() {
    // Nothing to clean up
}

// Get valid input from user
int Move::getPlayerInput(int maxChoice) {
    int choice;
    std::cin >> choice;
    
    // Check if input failed (non-integer)
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1; // Invalid
    }
    
    // Check if choice is in valid range (1 to maxChoice)
    if (choice < 1 || choice > maxChoice) {
        return -1; // Invalid
    }
    
    return choice;
}

// Get card choice from player with error handling
int Move::getCardChoice(PlayerSeat* player) {
    if (player == nullptr) {
        std::cout << "Invalid player!" << std::endl;
        return 0;
    }
    
    if (!player->hasCards()) {
        std::cout << player->getPlayerName() << " has no cards to play!" << std::endl;
        return 0;
    }
    
    int handSize = player->getHandSize();
    resetErrors();
    
    while (errorCount < 3) {
        std::cout << "\n" << player->getPlayerName() << ", choose a card (1-" << handSize << "): ";
        
        int choice = getPlayerInput(handSize);
        
        if (choice != -1) {
            // Valid choice - return 0-based index
            return choice - 1;
        } else {
            errorCount++;
            std::cout << "Invalid input! ";
            if (errorCount < 3) {
                std::cout << "Try again (" << (3 - errorCount) << " attempts remaining)." << std::endl;
            }
        }
    }
    
    // After 3 errors, automatically choose first card
    std::cout << "Too many errors! Automatically choosing first card." << std::endl;
    return 0;
}

// Execute a move: display hand, get choice, move card to center table
bool Move::executeMove(PlayerSeat* player, CenterTable* table) {
    if (player == nullptr || table == nullptr) {
        std::cout << "Invalid player or table!" << std::endl;
        return false;
    }
    
    // Check if it's player's turn
    if (!player->getTurn()) {
        std::cout << "It's not " << player->getPlayerName() << "'s turn!" << std::endl;
        return false;
    }
    
    // Check if player has cards
    if (!player->hasCards()) {
        std::cout << player->getPlayerName() << " has no cards to play!" << std::endl;
        return false;
    }
    
    // Display player's hand
    player->displayHand();
    
    // Get card choice (with error handling)
    int cardIndex = getCardChoice(player);
    
    // Remove the chosen card from player's hand
    std::pair<int, std::string> chosenCard = player->removeCard(cardIndex);
    
    if (chosenCard.first == -1) {
        std::cout << "Failed to remove card!" << std::endl;
        return false;
    }
    
    // Add the card to center table
    table->addPlayedCard(chosenCard);
    
    std::cout << player->getPlayerName() << " played: " 
              << chosenCard.first << " " << chosenCard.second << std::endl;
    
    return true;
}

// Get trick prediction from player with error handling
int Move::getTrickPrediction(PlayerSeat* player, int maxTricks) {
    if (player == nullptr) {
        std::cout << "Error: Player is null!" << std::endl;
        return 0;
    }
    
    int prediction = -1;
    int localErrorCount = 0;
    const int maxErrors = 3;
    
    std::cout << "\n" << player->getPlayerName() << ", predict tricks (0-" << maxTricks << "): ";
    
    while (localErrorCount < maxErrors) {
        std::cin >> prediction;
        
        // Check for input failure (non-integer input)
        if (std::cin.fail()) {
            std::cin.clear();  // Clear error flags
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // Discard invalid input
            localErrorCount++;
            std::cout << "Invalid input! Please enter a number." << std::endl;
            
            if (localErrorCount < maxErrors) {
                std::cout << player->getPlayerName() << ", predict tricks (0-" << maxTricks << "): ";
            }
            continue;
        }
        
        // Check if prediction is within valid range
        if (prediction < 0 || prediction > maxTricks) {
            localErrorCount++;
            std::cout << "Invalid prediction! Must be between 0 and " << maxTricks << "." << std::endl;
            
            if (localErrorCount < maxErrors) {
                std::cout << player->getPlayerName() << ", predict tricks (0-" << maxTricks << "): ";
            }
            continue;
        }
        
        // Valid prediction
        return prediction;
    }
    
    // Max errors reached - default to 0
    std::cout << "Too many errors! Defaulting to 0 tricks." << std::endl;
    return 0;
}

// Reset error count
void Move::resetErrors() {
    errorCount = 0;
}

// Get current error count
int Move::getErrorCount() const {
    return errorCount;
}
