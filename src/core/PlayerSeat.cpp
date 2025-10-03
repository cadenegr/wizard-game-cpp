#include "PlayerSeat.h"
#include "Cards.h"
#include <iostream>
#include <vector>

// Initialize static bot counter
int PlayerSeat::botCounter = 1;

// Default constructor - generates Bot name automatically
PlayerSeat::PlayerSeat() {
    playerName = "Bot" + std::to_string(botCounter);
    botCounter++;
    
    cards = nullptr;
    trick = nullptr;
    move = nullptr;
    score = 0;
    turn = false;
    tricksWon = 0;
}

// Constructor with custom name
PlayerSeat::PlayerSeat(const std::string& name) {
    playerName = name;
    
    cards = nullptr;
    trick = nullptr;
    move = nullptr;
    score = 0;
    turn = false;
    tricksWon = 0;
}

// Destructor
PlayerSeat::~PlayerSeat() {
    // Cleanup will be handled when Cards, Trick, and Move classes are defined
}

// Getters
std::string PlayerSeat::getPlayerName() const {
    return playerName;
}

Cards* PlayerSeat::getCards() const {
    return cards;
}

Trick* PlayerSeat::getTrick() const {
    return trick;
}

Move* PlayerSeat::getMove() const {
    return move;
}

int PlayerSeat::getScore() const {
    return score;
}

bool PlayerSeat::getTurn() const {
    return turn;
}

int PlayerSeat::getTricksWon() const {
    return tricksWon;
}

int PlayerSeat::getCurrentPrediction() const {
    if (predictionHistory.empty()) {
        return 0;  // Default if no prediction made
    }
    return predictionHistory.back();  // Return most recent prediction
}

const std::vector<int>& PlayerSeat::getPredictionHistory() const {
    return predictionHistory;
}

// Setters
void PlayerSeat::setPlayerName(const std::string& name) {
    playerName = name;
}

void PlayerSeat::setCards(Cards* c) {
    cards = c;
}

void PlayerSeat::setTrick(Trick* t) {
    trick = t;
}

void PlayerSeat::setMove(Move* m) {
    move = m;
}

void PlayerSeat::setScore(int s) {
    score = s;
}

void PlayerSeat::setTurn(bool t) {
    turn = t;
}

// Game methods
void PlayerSeat::addScore(int points) {
    score += points;
}

void PlayerSeat::resetScore() {
    score = 0;
}

void PlayerSeat::displayInfo() const {
    std::cout << "\n=== Player Seat Info ===" << std::endl;
    std::cout << "Player Name: " << playerName << std::endl;
    std::cout << "Score: " << score << std::endl;
    std::cout << "Turn: " << (turn ? "Yes" : "No") << std::endl;
    std::cout << "Cards in hand: " << hand.size() << std::endl;
    std::cout << "Tricks won: " << tricksWon << std::endl;
    std::cout << "Current prediction: " << getCurrentPrediction() << std::endl;
    std::cout << "Cards: " << (cards != nullptr ? "Assigned" : "Not assigned") << std::endl;
    std::cout << "Trick: " << (trick != nullptr ? "Assigned" : "Not assigned") << std::endl;
    std::cout << "Move: " << (move != nullptr ? "Assigned" : "Not assigned") << std::endl;
    std::cout << "=======================\n" << std::endl;
}

// Trick management methods
void PlayerSeat::setPrediction(int prediction) {
    predictionHistory.push_back(prediction);
    std::cout << playerName << " prediction stored: " << prediction << std::endl;
}

void PlayerSeat::addTricksWon(int tricks) {
    tricksWon += tricks;
}

void PlayerSeat::resetTricksWon() {
    tricksWon = 0;
}

// Hand management methods

// Add a card to the player's hand (max 20 cards)
bool PlayerSeat::addCard(const std::pair<int, std::string>& card) {
    if (hand.size() >= 20) {
        std::cout << "Hand is full! Cannot add more cards." << std::endl;
        return false;
    }
    
    hand.push_back(card);
    std::cout << playerName << " added card: " << card.first << " " << card.second << std::endl;
    return true;
}

// Remove and return the card at specific index
std::pair<int, std::string> PlayerSeat::removeCard(int index) {
    if (hand.empty()) {
        std::cout << playerName << " has no cards to remove!" << std::endl;
        return std::make_pair(-1, "None");
    }
    
    if (index < 0 || index >= static_cast<int>(hand.size())) {
        std::cout << "Invalid card index!" << std::endl;
        return std::make_pair(-1, "None");
    }
    
    std::pair<int, std::string> card = hand[index];
    hand.erase(hand.begin() + index);
    std::cout << playerName << " removed card: " << card.first << " " << card.second << std::endl;
    return card;
}

// Get card at specific index without removing it
std::pair<int, std::string> PlayerSeat::getCardAt(int index) const {
    if (index < 0 || index >= static_cast<int>(hand.size())) {
        std::cout << "Invalid card index!" << std::endl;
        return std::make_pair(-1, "None");
    }
    return hand[index];
}

// Draw a card from the Cards deck
bool PlayerSeat::drawFromDeck(Cards* deck) {
    if (deck == nullptr) {
        std::cout << "No deck available!" << std::endl;
        return false;
    }
    
    if (!deck->hasCards()) {
        std::cout << "Deck is empty!" << std::endl;
        return false;
    }
    
    if (hand.size() >= 20) {
        std::cout << playerName << "'s hand is full!" << std::endl;
        return false;
    }
    
    std::pair<int, std::string> card = deck->drawCard();
    hand.push_back(card);
    std::cout << playerName << " drew card: " << card.first << " " << card.second << std::endl;
    return true;
}

// Get the number of cards in hand
int PlayerSeat::getHandSize() const {
    return hand.size();
}

// Check if player has any cards
bool PlayerSeat::hasCards() const {
    return !hand.empty();
}

// Clear all cards from hand
void PlayerSeat::clearHand() {
    hand.clear();
    std::cout << playerName << "'s hand cleared." << std::endl;
}

// Display all cards in the player's hand
void PlayerSeat::displayHand() const {
    std::cout << "\n=== " << playerName << "'s Hand ===" << std::endl;
    
    if (hand.empty()) {
        std::cout << "No cards in hand." << std::endl;
    } else {
        std::cout << "Cards in hand: " << hand.size() << std::endl;
        
        for (size_t i = 0; i < hand.size(); i++) {
            std::cout << "  [" << (i + 1) << "] " 
                      << hand[i].first << " " << hand[i].second << std::endl;
        }
    }
    
    std::cout << "========================\n" << std::endl;
}
