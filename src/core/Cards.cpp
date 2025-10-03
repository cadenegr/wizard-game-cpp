#include "Cards.h"
#include <iostream>
#include <algorithm>
#include <random>
#include <chrono>

// Constructor
Cards::Cards() {
    // Deck starts empty, call shuffleCards() to fill it
}

// Destructor
Cards::~Cards() {
    clearDeck();
}

// Create all 60 cards (0-14 for each of 4 suits)
std::vector<std::pair<int, std::string>> Cards::createFullDeck() const {
    std::vector<std::pair<int, std::string>> deck;
    std::vector<std::string> suits = {"Blue", "Red", "Yellow", "Green"};
    
    // Create cards 0-14 for each suit
    for (const auto& suit : suits) {
        for (int number = 0; number <= 14; number++) {
            deck.push_back(std::make_pair(number, suit));
        }
    }
    
    return deck;
}

// Shuffle and fill the deck with all 60 cards randomly
void Cards::shuffleCards() {
    // Clear existing cards
    clearDeck();
    
    // Create full deck
    std::vector<std::pair<int, std::string>> deck = createFullDeck();
    
    // Shuffle using random device and current time as seed
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::shuffle(deck.begin(), deck.end(), std::default_random_engine(seed));
    
    // Assign shuffled deck
    playableCards = deck;
    
    std::cout << "Deck shuffled! " << playableCards.size() << " cards ready." << std::endl;
}

// Draw a card from the end of the vector (top of deck)
std::pair<int, std::string> Cards::drawCard() {
    if (playableCards.empty()) {
        std::cout << "Warning: No cards left to draw!" << std::endl;
        return std::make_pair(-1, "None");
    }
    
    std::pair<int, std::string> card = playableCards.back();
    playableCards.pop_back();
    return card;
}

// Check if there are cards left
bool Cards::hasCards() const {
    return !playableCards.empty();
}

// Get the number of remaining cards
int Cards::getRemainingCards() const {
    return playableCards.size();
}

// Peek at the top card without removing it
std::pair<int, std::string> Cards::peekTopCard() const {
    if (playableCards.empty()) {
        std::cout << "Warning: No cards in deck!" << std::endl;
        return std::make_pair(-1, "None");
    }
    
    return playableCards.back();
}

// Clear all cards from the deck
void Cards::clearDeck() {
    playableCards.clear();
}

// Display deck information
void Cards::displayDeckInfo() const {
    std::cout << "\n=== Deck Information ===" << std::endl;
    std::cout << "Remaining cards: " << getRemainingCards() << std::endl;
    
    if (hasCards()) {
        auto topCard = peekTopCard();
        std::cout << "Top card: " << topCard.first << " " << topCard.second << std::endl;
    } else {
        std::cout << "Deck is empty!" << std::endl;
    }
    std::cout << "=======================\n" << std::endl;
}
