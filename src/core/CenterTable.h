#ifndef CENTERTABLE_H
#define CENTERTABLE_H

#include <vector>
#include <utility> // for std::pair
#include <string>

// Forward declarations
class Cards;
class Round;

class CenterTable {
private:
    std::pair<int, std::string> trumpCard;              // Current trump card
    int numberCards;                                     // Deck size (0-60)
    std::vector<std::pair<int, std::string>> cardsDisplayed;  // Cards played by players
    std::vector<std::string> playerNames;                // Names of players who played cards (parallel to cardsDisplayed)
    int numberPlays;                                     // Equals currentRound
    int numberSeats;                                     // Number of players (for checking if full)
    
public:
    // Constructors
    CenterTable();
    CenterTable(int seats);
    
    // Destructor
    ~CenterTable();
    
    // Trump card management
    void drawTrump(Cards* deck);                        // Draw trump card from deck
    void clearTrump();                                   // Remove trump card
    std::pair<int, std::string> getTrumpCard() const;
    bool hasTrump() const;
    
    // Played cards management
    void addPlayedCard(const std::pair<int, std::string>& card, const std::string& playerName);  // Add a card from a player
    void clearPlayedCards();                             // Remove all played cards
    bool isFull() const;                                 // Check if all players have played
    int getPlayedCardsCount() const;
    const std::vector<std::pair<int, std::string>>& getPlayedCards() const;  // Get all played cards
    const std::vector<std::string>& getPlayerNames() const;  // Get all player names who played
    
    // Number of plays management
    void setNumberPlays(int plays);
    int getNumberPlays() const;
    void decrementNumberPlays();
    
    // Deck tracking
    void updateDeckSize(Cards* deck);                   // Update numberCards from deck
    int getDeckSize() const;
    
    // Number of seats
    void setNumberSeats(int seats);
    int getNumberSeats() const;
    
    // Display
    void displayCards() const;                          // Display trump and all played cards
    
    // Round management
    void clearRound();                                  // Clear trump and played cards, decrement numberPlays
    void resetTable();                                  // Reset entire table
};

#endif // CENTERTABLE_H
