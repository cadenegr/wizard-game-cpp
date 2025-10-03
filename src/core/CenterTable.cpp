#include "CenterTable.h"
#include "Cards.h"
#include <iostream>

// Default constructor
CenterTable::CenterTable() {
    trumpCard = std::make_pair(-1, "None");
    numberCards = 0;
    numberPlays = 0;
    numberSeats = 0;
}

// Constructor with number of seats
CenterTable::CenterTable(int seats) {
    trumpCard = std::make_pair(-1, "None");
    numberCards = 0;
    numberPlays = 0;
    numberSeats = seats;
}

// Destructor
CenterTable::~CenterTable() {
    cardsDisplayed.clear();
}

// Draw trump card from deck
void CenterTable::drawTrump(Cards* deck) {
    if (deck == nullptr) {
        std::cout << "No deck available!" << std::endl;
        return;
    }
    
    if (!deck->hasCards()) {
        std::cout << "Deck is empty! Cannot draw trump." << std::endl;
        return;
    }
    
    trumpCard = deck->drawCard();
    updateDeckSize(deck);
    std::cout << "Trump card drawn: " << trumpCard.first << " " << trumpCard.second << std::endl;
    displayCards();  // Display immediately after drawing trump
}

// Clear trump card
void CenterTable::clearTrump() {
    trumpCard = std::make_pair(-1, "None");
}

// Get trump card
std::pair<int, std::string> CenterTable::getTrumpCard() const {
    return trumpCard;
}

// Check if trump card exists
bool CenterTable::hasTrump() const {
    return (trumpCard.first != -1);
}

// Add a played card from a player
void CenterTable::addPlayedCard(const std::pair<int, std::string>& card, const std::string& playerName) {
    if (isFull()) {
        std::cout << "All players have already played! Cannot add more cards." << std::endl;
        return;
    }
    
    cardsDisplayed.push_back(card);
    playerNames.push_back(playerName);
    std::cout << "Card played: " << card.first << " " << card.second << std::endl;
    displayCards();  // Display after each card is played
}

// Clear all played cards
void CenterTable::clearPlayedCards() {
    cardsDisplayed.clear();
    playerNames.clear();
}

// Check if all players have played (vector is full)
bool CenterTable::isFull() const {
    return (cardsDisplayed.size() >= static_cast<size_t>(numberSeats));
}

// Get number of cards played
int CenterTable::getPlayedCardsCount() const {
    return cardsDisplayed.size();
}

// Get all played cards
const std::vector<std::pair<int, std::string>>& CenterTable::getPlayedCards() const {
    return cardsDisplayed;
}

// Get all player names who played
const std::vector<std::string>& CenterTable::getPlayerNames() const {
    return playerNames;
}

// Set number of plays (usually from currentRound)
void CenterTable::setNumberPlays(int plays) {
    numberPlays = plays;
}

// Get number of plays
int CenterTable::getNumberPlays() const {
    return numberPlays;
}

// Decrement number of plays
void CenterTable::decrementNumberPlays() {
    if (numberPlays > 0) {
        numberPlays--;
        std::cout << "Number of plays remaining: " << numberPlays << std::endl;
    }
}

// Update deck size from Cards object
void CenterTable::updateDeckSize(Cards* deck) {
    if (deck != nullptr) {
        numberCards = deck->getRemainingCards();
    }
}

// Get deck size
int CenterTable::getDeckSize() const {
    return numberCards;
}

// Set number of seats
void CenterTable::setNumberSeats(int seats) {
    numberSeats = seats;
}

// Get number of seats
int CenterTable::getNumberSeats() const {
    return numberSeats;
}

// Display trump and all played cards
void CenterTable::displayCards() const {
    std::cout << "\n╔════════════════════════════════╗" << std::endl;
    std::cout << "║      CENTER TABLE              ║" << std::endl;
    std::cout << "╠════════════════════════════════╣" << std::endl;
    
    // Display trump card
    if (hasTrump()) {
        std::cout << "║ Trump: [" << trumpCard.first << " " << trumpCard.second << "]";
        // Padding for alignment
        int padding = 21 - (std::to_string(trumpCard.first).length() + trumpCard.second.length());
        for (int i = 0; i < padding; i++) std::cout << " ";
        std::cout << "║" << std::endl;
    } else {
        std::cout << "║ Trump: [None]                  ║" << std::endl;
    }
    
    // Display lead suit (determined from first non-Jester card played)
    if (cardsDisplayed.empty()) {
        std::cout << "║ Lead Suit: [None]              ║" << std::endl;
    } else {
        // Find first non-Jester card to determine lead suit
        std::string leadSuit = "None";
        for (const auto& card : cardsDisplayed) {
            if (card.first != 0) {  // Not a Jester (0)
                leadSuit = card.second;
                break;
            }
        }
        std::cout << "║ Lead Suit: [" << leadSuit << "]";
        int padding = 20 - leadSuit.length();
        for (int i = 0; i < padding; i++) std::cout << " ";
        std::cout << "║" << std::endl;
    }
    
    std::cout << "╠════════════════════════════════╣" << std::endl;
    
    // Display played cards
    if (cardsDisplayed.empty()) {
        std::cout << "║ No cards played yet            ║" << std::endl;
    } else {
        std::cout << "║ Played Cards:                  ║" << std::endl;
        for (size_t i = 0; i < cardsDisplayed.size(); i++) {
            // Use actual player name if available, otherwise fallback to "Player X"
            std::string playerName = (i < playerNames.size()) ? playerNames[i] : ("Player " + std::to_string(i + 1));
            
            std::cout << "║   " << playerName << ": [" 
                      << cardsDisplayed[i].first << " " 
                      << cardsDisplayed[i].second << "]";
            
            // Dynamic padding based on player name length and card length
            int contentLength = 3 + playerName.length() + 4 + 
                               std::to_string(cardsDisplayed[i].first).length() + 1 + 
                               cardsDisplayed[i].second.length() + 1;
            int padding = 32 - contentLength;
            for (int j = 0; j < padding; j++) std::cout << " ";
            std::cout << "║" << std::endl;
        }
    }
    
    std::cout << "╠════════════════════════════════╣" << std::endl;
    std::cout << "║ Deck: " << numberCards << " cards";
    int padding = 21 - std::to_string(numberCards).length();
    for (int i = 0; i < padding; i++) std::cout << " ";
    std::cout << "║" << std::endl;
    std::cout << "║ Plays remaining: " << numberPlays;
    padding = 14 - std::to_string(numberPlays).length();
    for (int i = 0; i < padding; i++) std::cout << " ";
    std::cout << "║" << std::endl;
    std::cout << "╚════════════════════════════════╝\n" << std::endl;
}

// Clear trump and played cards, decrement numberPlays
void CenterTable::clearRound() {
    clearTrump();
    clearPlayedCards();
    decrementNumberPlays();
    std::cout << "Round cleared!" << std::endl;
}

// Reset entire table
void CenterTable::resetTable() {
    clearTrump();
    clearPlayedCards();
    numberPlays = 0;
    numberCards = 0;
    std::cout << "Table reset!" << std::endl;
}
