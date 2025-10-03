#include "Move.h"
#include "../core/PlayerSeat.h"
#include "../core/CenterTable.h"
#include "../engine/GameLogic.h"
#include <iostream>
#include <limits>

// Constructor
Move::Move() {
    errorCount = 0;
    gameLogic = nullptr;
}

// Constructor with GameLogic
Move::Move(GameLogic* logic) {
    errorCount = 0;
    gameLogic = logic;
}

// Destructor
Move::~Move() {
    // Note: We don't delete gameLogic - it's managed by GameEngine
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

// Get the index of the first valid card (for default after errors)
int Move::getFirstValidCard(PlayerSeat* player, const std::string& leadSuit) const {
    if (player == nullptr || !player->hasCards() || gameLogic == nullptr) {
        return 0; // Fallback to first card
    }
    
    int handSize = player->getHandSize();
    std::vector<std::pair<int, std::string>> playerHand;
    
    // Build player hand vector
    for (int i = 0; i < handSize; i++) {
        playerHand.push_back(player->getCardAt(i));
    }
    
    // Find first valid card using GameLogic
    for (int i = 0; i < handSize; i++) {
        std::pair<int, std::string> card = player->getCardAt(i);
        if (gameLogic->isValidMove(card, playerHand, leadSuit)) {
            return i;
        }
    }
    
    return 0; // Fallback to first card
}

// Get card choice from player with error handling and suit validation
int Move::getCardChoice(PlayerSeat* player, CenterTable* table) {
    if (player == nullptr || gameLogic == nullptr) {
        std::cout << "Invalid player or game logic!" << std::endl;
        return 0;
    }
    
    if (!player->hasCards()) {
        std::cout << player->getPlayerName() << " has no cards to play!" << std::endl;
        return 0;
    }
    
    // Determine lead suit from center table
    std::string leadSuit = "None";
    if (table != nullptr && table->getPlayedCardsCount() > 0) {
        const std::vector<std::pair<int, std::string>>& playedCards = table->getPlayedCards();
        // Find first non-Jester card for lead suit
        for (const auto& card : playedCards) {
            if (card.first != 0) {  // Not a Jester
                leadSuit = card.second;
                break;
            }
        }
    }
    
    int handSize = player->getHandSize();
    resetErrors();
    
    // Build player hand vector for GameLogic validation
    std::vector<std::pair<int, std::string>> playerHand;
    for (int i = 0; i < handSize; i++) {
        playerHand.push_back(player->getCardAt(i));
    }
    
    while (errorCount < 3) {
        std::cout << "\n" << player->getPlayerName() << ", choose a card (1-" << handSize << "): ";
        
        int choice = getPlayerInput(handSize);
        
        if (choice != -1) {
            // Valid range - now check suit rules using GameLogic
            int cardIndex = choice - 1;
            std::pair<int, std::string> selectedCard = player->getCardAt(cardIndex);
            
            if (gameLogic->isValidMove(selectedCard, playerHand, leadSuit)) {
                // Valid choice - return 0-based index
                return cardIndex;
            } else {
                // Invalid suit play
                errorCount++;
                std::cout << "❌ You must follow suit! Lead suit is " << leadSuit << ". ";
                if (errorCount < 3) {
                    std::cout << "Try again (" << (3 - errorCount) << " attempts remaining)." << std::endl;
                }
            }
        } else {
            errorCount++;
            std::cout << "Invalid input! ";
            if (errorCount < 3) {
                std::cout << "Try again (" << (3 - errorCount) << " attempts remaining)." << std::endl;
            }
        }
    }
    
    // After 3 errors, automatically choose first valid card
    std::cout << "Too many errors! Automatically choosing first valid card." << std::endl;
    
    return getFirstValidCard(player, leadSuit);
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
    
    // Get card choice (with error handling and suit validation)
    int cardIndex = getCardChoice(player, table);
    
    // Remove the chosen card from player's hand
    std::pair<int, std::string> chosenCard = player->removeCard(cardIndex);
    
    if (chosenCard.first == -1) {
        std::cout << "Failed to remove card!" << std::endl;
        return false;
    }
    
    // Add the card to center table with player name
    table->addPlayedCard(chosenCard, player->getPlayerName());
    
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
