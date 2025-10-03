#ifndef PLAYERSEAT_H
#define PLAYERSEAT_H

#include <string>
#include <vector>
#include <utility> // for std::pair

// Forward declarations for future classes
class Cards;
class Trick;
class Move;

class PlayerSeat {
private:
    // Static counter for auto-generating Bot names
    static int botCounter;
    
    // Player identification
    std::string playerName;
    
    // Game components (to be defined later)
    Cards* cards;
    Trick* trick;
    Move* move;
    
    // Player's hand - vector to hold cards (max 20)
    std::vector<std::pair<int, std::string>> hand;
    
    // Game state
    int score;
    bool turn;
    int tricksWon;  // Tracks tricks won in current round
    
    // Prediction history - stores all trick predictions across rounds
    std::vector<int> predictionHistory;
    
public:
    // Constructors
    PlayerSeat();                           // Default constructor - generates Bot name
    PlayerSeat(const std::string& name);    // Constructor with custom name
    
    // Destructor
    ~PlayerSeat();
    
    // Getters
    std::string getPlayerName() const;
    Cards* getCards() const;
    Trick* getTrick() const;
    Move* getMove() const;
    int getScore() const;
    bool getTurn() const;
    int getTricksWon() const;
    int getCurrentPrediction() const;  // Get prediction for current round
    const std::vector<int>& getPredictionHistory() const;
    
    // Setters
    void setPlayerName(const std::string& name);
    void setCards(Cards* c);
    void setTrick(Trick* t);
    void setMove(Move* m);
    void setScore(int s);
    void setTurn(bool t);
    
    // Game methods
    void addScore(int points);
    void resetScore();
    void displayInfo() const;
    
    // Trick management
    void setPrediction(int prediction);      // Set prediction for current round
    void addTricksWon(int tricks = 1);       // Increment tricks won
    void resetTricksWon();                   // Reset tricks won (at round start)
    
    // Hand management methods
    bool addCard(const std::pair<int, std::string>& card);       // Add card to hand (checks max 20)
    std::pair<int, std::string> removeCard(int index);           // Remove card at specific index
    std::pair<int, std::string> getCardAt(int index) const;      // Get card at specific index without removing
    bool drawFromDeck(Cards* deck);                              // Draw a card from Cards deck
    int getHandSize() const;                                     // Get number of cards in hand
    bool hasCards() const;                                       // Check if player has any cards
    void clearHand();                                            // Remove all cards from hand
    void displayHand() const;                                    // Show all cards in hand
};

#endif // PLAYERSEAT_H
