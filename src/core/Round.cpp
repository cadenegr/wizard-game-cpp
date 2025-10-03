#include "Round.h"
#include <iostream>

// Default constructor - sets numberSeats to 0
Round::Round() {
    numberSeats = 0;
    numberRounds = 0;
    currentRound = 1;
    gameEnd = (numberRounds == 0); // true if numberRounds is 0
}

// Constructor with number of seats
Round::Round(int seats) {
    // Validate seats (must be 3-6), otherwise default to 0
    if (seats >= 3 && seats <= 6) {
        numberSeats = seats;
    } else {
        numberSeats = 0;
        std::cout << "Invalid number of seats! Set to default (0)." << std::endl;
    }
    
    calculateNumberRounds();
    currentRound = 1;
    gameEnd = (numberRounds == 0); // true if numberRounds is 0
}

// Destructor
Round::~Round() {
    // Nothing to clean up
}

// Calculate numberRounds based on numberSeats
void Round::calculateNumberRounds() {
    switch (numberSeats) {
        case 3:
            numberRounds = 20;
            break;
        case 4:
            numberRounds = 15;
            break;
        case 5:
            numberRounds = 12;
            break;
        case 6:
            numberRounds = 10;
            break;
        default:
            numberRounds = 0;
            break;
    }
}

// Advance to the next round
void Round::nextRound() {
    if (!gameEnd) {
        currentRound++;
        
        // Check if we've reached the end
        if (currentRound > numberRounds) {
            gameEnd = true;
            std::cout << "Game Over! All rounds completed." << std::endl;
        } else {
            std::cout << "Advanced to Round " << currentRound << std::endl;
        }
    } else {
        std::cout << "Game has already ended!" << std::endl;
    }
}

// Getters
int Round::getNumberRounds() const {
    return numberRounds;
}

int Round::getNumberSeats() const {
    return numberSeats;
}

int Round::getCurrentRound() const {
    return currentRound;
}

bool Round::isGameEnd() const {
    return gameEnd;
}

// Setter for number of seats (recalculates rounds)
void Round::setNumberSeats(int seats) {
    if (seats >= 3 && seats <= 6) {
        numberSeats = seats;
        calculateNumberRounds();
        currentRound = 1;
        gameEnd = (numberRounds == 0);
        std::cout << "Number of seats set to " << seats << std::endl;
        std::cout << "Total rounds: " << numberRounds << std::endl;
    } else {
        numberSeats = 0;
        numberRounds = 0;
        gameEnd = true;
        std::cout << "Invalid number of seats! Set to default (0)." << std::endl;
    }
}

// Reset the game to round 1
void Round::resetGame() {
    currentRound = 1;
    gameEnd = (numberRounds == 0);
    std::cout << "Game reset to Round 1" << std::endl;
}

// Display round information
void Round::displayRoundInfo() const {
    std::cout << "\n=== Round Information ===" << std::endl;
    std::cout << "Number of Seats: " << numberSeats << std::endl;
    std::cout << "Total Rounds: " << numberRounds << std::endl;
    std::cout << "Current Round: " << currentRound << std::endl;
    std::cout << "Game Status: " << (gameEnd ? "Ended" : "In Progress") << std::endl;
    std::cout << "========================\n" << std::endl;
}

// Check if a specific round number is valid
bool Round::isValidRound(int round) const {
    return (round >= 1 && round <= numberRounds);
}
