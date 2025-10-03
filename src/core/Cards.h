#ifndef CARDS_H
#define CARDS_H

#include <string>
#include <utility> // for std::pair
#include <vector>

class Cards {
private:
    // Vector to hold playable cards (number, suit)
    // Number: 0-14, Suit: "Blue", "Red", "Yellow", "Green"
    std::vector<std::pair<int, std::string>> playableCards;
    
    // Helper method to create all 60 cards
    std::vector<std::pair<int, std::string>> createFullDeck() const;
    
public:
    // Constructor
    Cards();
    
    // Destructor
    ~Cards();
    
    // Shuffle and fill the deck with all 60 cards
    void shuffleCards();
    
    // Draw a card from the end of the vector (top of deck)
    std::pair<int, std::string> drawCard();
    
    // Check if there are cards left
    bool hasCards() const;
    
    // Get the number of remaining cards
    int getRemainingCards() const;
    
    // Peek at the top card without removing it
    std::pair<int, std::string> peekTopCard() const;
    
    // Clear all cards from the deck
    void clearDeck();
    
    // Display deck information
    void displayDeckInfo() const;
};

#endif // CARDS_H
