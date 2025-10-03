#include "GameLogic.h"
#include "../core/PlayerSeat.h"
#include <iostream>

// Constructor
GameLogic::GameLogic() {
    // Nothing to initialize
}

// Destructor
GameLogic::~GameLogic() {
    // Nothing to clean up
}

// Check if card is a Wizard (value 14)
bool GameLogic::isWizard(const std::pair<int, std::string>& card) const {
    return card.first == 14;
}

// Check if card is a Jester (value 0)
bool GameLogic::isJester(const std::pair<int, std::string>& card) const {
    return card.first == 0;
}

// Check if card matches the trump suit
bool GameLogic::isTrumpSuit(const std::pair<int, std::string>& card, const std::string& trumpSuit) const {
    return card.second == trumpSuit;
}

// Get trump suit from trump card
std::string GameLogic::getTrumpSuit(const std::pair<int, std::string>& trumpCard) const {
    // If trump is Wizard or Jester, no trump suit
    if (isWizard(trumpCard) || isJester(trumpCard)) {
        return "None";
    }
    return trumpCard.second;
}

// Determine the winner of a trick
// Returns the index (0-based) of the winning player in play order
int GameLogic::determineTrickWinner(
    const std::vector<std::pair<int, std::string>>& cardsPlayed,
    const std::pair<int, std::string>& trumpCard,
    const std::vector<PlayerSeat*>& playersInOrder
) const {
    
    if (cardsPlayed.empty()) {
        std::cout << "Error: No cards played!" << std::endl;
        return -1;
    }
    
    std::string trumpSuit = getTrumpSuit(trumpCard);
    std::string leadSuit = cardsPlayed[0].second;  // First card sets the lead suit
    
    // If first card is Jester, find first non-Jester for lead suit
    for (const auto& card : cardsPlayed) {
        if (!isJester(card)) {
            leadSuit = card.second;
            break;
        }
    }
    
    int winnerIndex = 0;
    std::pair<int, std::string> winningCard = cardsPlayed[0];
    
    std::cout << "\n--- TRICK EVALUATION ---" << std::endl;
    std::cout << "Trump suit: " << trumpSuit << std::endl;
    std::cout << "Lead suit: " << leadSuit << std::endl;
    
    // Evaluate each card
    for (size_t i = 0; i < cardsPlayed.size(); i++) {
        // Display with actual player name instead of "Player 1, Player 2"
        std::string playerName = (i < playersInOrder.size()) ? playersInOrder[i]->getPlayerName() : "Player";
        
        std::cout << playerName << " played: " 
                  << cardsPlayed[i].first << " " << cardsPlayed[i].second;
        
        if (isWizard(cardsPlayed[i])) {
            std::cout << " (WIZARD!)";
            winningCard = cardsPlayed[i];
            winnerIndex = i;
            // Wizard always wins, but continue to show all cards
        } else if (isJester(cardsPlayed[i])) {
            std::cout << " (Jester)";
        } else if (isBetterCard(cardsPlayed[i], winningCard, trumpSuit, leadSuit)) {
            std::cout << " <- NEW WINNER";
            winningCard = cardsPlayed[i];
            winnerIndex = i;
        }
        
        std::cout << std::endl;
    }
    
    std::string winnerName = (winnerIndex < static_cast<int>(playersInOrder.size())) ? 
                             playersInOrder[winnerIndex]->getPlayerName() : "Player";
    std::cout << "Winner: " << winnerName
              << " with " << winningCard.first << " " << winningCard.second << std::endl;
    std::cout << "========================\n" << std::endl;
    
    return winnerIndex;
}

// Compare two cards - returns true if card1 beats card2
bool GameLogic::isBetterCard(
    const std::pair<int, std::string>& card1,
    const std::pair<int, std::string>& card2,
    const std::string& trumpSuit,
    const std::string& leadSuit
) const {
    
    // Wizard always wins
    if (isWizard(card1)) return true;
    if (isWizard(card2)) return false;
    
    // Jester always loses
    if (isJester(card1)) return false;
    if (isJester(card2)) return true;
    
    bool card1IsTrump = isTrumpSuit(card1, trumpSuit);
    bool card2IsTrump = isTrumpSuit(card2, trumpSuit);
    
    // Trump beats non-trump
    if (card1IsTrump && !card2IsTrump) return true;
    if (!card1IsTrump && card2IsTrump) return false;
    
    // If both are trump, higher value wins
    if (card1IsTrump && card2IsTrump) {
        return card1.first > card2.first;
    }
    
    bool card1IsLead = (card1.second == leadSuit);
    bool card2IsLead = (card2.second == leadSuit);
    
    // Lead suit beats non-lead suit
    if (card1IsLead && !card2IsLead) return true;
    if (!card1IsLead && card2IsLead) return false;
    
    // If both follow lead suit, higher value wins
    if (card1IsLead && card2IsLead) {
        return card1.first > card2.first;
    }
    
    // If neither trump nor lead, first card wins (card2 is currently winning)
    return false;
}

// Check if a move is valid (player must follow lead suit if they have it)
bool GameLogic::isValidMove(
    const std::pair<int, std::string>& card,
    const std::vector<std::pair<int, std::string>>& playerHand,
    const std::string& leadSuit
) const {
    
    // First card of trick is always valid
    if (leadSuit == "None" || leadSuit.empty()) {
        return true;
    }
    
    // Wizard and Jester can always be played
    if (isWizard(card) || isJester(card)) {
        return true;
    }
    
    // If player doesn't have the lead suit, any card is valid
    if (!hasLeadSuit(playerHand, leadSuit)) {
        return true;
    }
    
    // If player has lead suit, must play it
    return (card.second == leadSuit);
}

// Check if player has any cards of the lead suit
bool GameLogic::hasLeadSuit(
    const std::vector<std::pair<int, std::string>>& playerHand,
    const std::string& leadSuit
) const {
    
    if (leadSuit == "None" || leadSuit.empty()) {
        return false;
    }
    
    for (const auto& card : playerHand) {
        // Count ALL cards of the lead suit, including Wizards and Jesters
        // If you have ANY card of the lead suit, you must play a card of that suit
        // (though Wizards and Jesters of any suit can always be played)
        if (card.second == leadSuit) {
            return true;
        }
    }
    
    return false;
}
