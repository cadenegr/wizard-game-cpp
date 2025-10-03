#include "Trick.h"
#include <iostream>

// Constructor - initializes playerChoice to default (0)
Trick::Trick() {
    playerChoice = 0;
}

// Destructor
Trick::~Trick() {
    // Nothing to clean up
}

// Set player choice with validation based on current round number
void Trick::setPlayerChoice(int choice, int currentRound) {
    if (isValidChoice(choice, currentRound)) {
        playerChoice = choice;
        std::cout << "Choice set to: " << playerChoice << std::endl;
    } else {
        playerChoice = 0; // Set to default if outside range
        std::cout << "Invalid choice! Set to default (0)." << std::endl;
        std::cout << "Valid range for round " << currentRound << " is: 0 to " << currentRound << std::endl;
    }
}

// Get the current player choice
int Trick::getPlayerChoice() const {
    return playerChoice;
}

// Reset choice to default (0)
void Trick::resetChoice() {
    playerChoice = 0;
}

// Display current choice
void Trick::displayChoice() const {
    std::cout << "\n=== Trick Choice ===" << std::endl;
    std::cout << "Current choice: " << playerChoice << std::endl;
    std::cout << "===================\n" << std::endl;
}

// Helper method to check if choice is valid for given round
bool Trick::isValidChoice(int choice, int currentRound) const {
    // Choice must be between 0 and currentRound (inclusive)
    // Also must not exceed maximum of 20
    if (currentRound < 0 || currentRound > 20) {
        return false;
    }
    return (choice >= 0 && choice <= currentRound && choice <= 20);
}

// Get the maximum allowed choice for a given round
int Trick::getMaxChoice(int currentRound) const {
    if (currentRound < 0) {
        return 0;
    }
    if (currentRound > 20) {
        return 20;
    }
    return currentRound;
}
