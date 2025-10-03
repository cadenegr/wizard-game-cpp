#ifndef GAMELOGIC_H
#define GAMELOGIC_H

#include <vector>
#include <utility> // for std::pair
#include <string>

// Forward declaration
class PlayerSeat;

class GameLogic {
private:
    // Helper methods for card evaluation
    bool isWizard(const std::pair<int, std::string>& card) const;
    bool isJester(const std::pair<int, std::string>& card) const;
    bool isTrumpSuit(const std::pair<int, std::string>& card, const std::string& trumpSuit) const;
    
public:
    // Constructor
    GameLogic();
    
    // Destructor
    ~GameLogic();
    
    // Main trick winner determination
    // Returns the index of the winning player (in play order, not player array)
    int determineTrickWinner(
        const std::vector<std::pair<int, std::string>>& cardsPlayed,
        const std::pair<int, std::string>& trumpCard,
        const std::vector<PlayerSeat*>& playersInOrder
    ) const;
    
    // Card comparison - returns true if card1 beats card2
    bool isBetterCard(
        const std::pair<int, std::string>& card1,
        const std::pair<int, std::string>& card2,
        const std::string& trumpSuit,
        const std::string& leadSuit
    ) const;
    
    // Validation - check if a move is valid (must follow lead suit if possible)
    bool isValidMove(
        const std::pair<int, std::string>& card,
        const std::vector<std::pair<int, std::string>>& playerHand,
        const std::string& leadSuit
    ) const;
    
    // Check if player has any cards of the lead suit
    bool hasLeadSuit(
        const std::vector<std::pair<int, std::string>>& playerHand,
        const std::string& leadSuit
    ) const;
    
    // Get trump suit from trump card
    std::string getTrumpSuit(const std::pair<int, std::string>& trumpCard) const;
};

#endif // GAMELOGIC_H
