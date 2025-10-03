#include "GameEngine.h"
#include "../core/Cards.h"
#include "../core/PlayerSeat.h"
#include "../core/CenterTable.h"
#include "../core/Round.h"
#include "../core/Trick.h"
#include "TurnManager.h"
#include "ScoreCalculator.h"
#include "GameLogic.h"
#include "../input/Move.h"
#include <iostream>

// Constructor
GameEngine::GameEngine() {
    deck = nullptr;
    table = nullptr;
    round = nullptr;
    turnManager = nullptr;
    scoreCalculator = nullptr;
    moveHandler = nullptr;
    gameLogic = nullptr;
    isRunning = false;
    numberOfPlayers = 0;
}

// Destructor
GameEngine::~GameEngine() {
    cleanup();
}

// Initialize game with specified number of players
void GameEngine::initialize(int numPlayers) {
    std::cout << "\n╔════════════════════════════════════╗" << std::endl;
    std::cout << "║   WIZARD CARD GAME - INITIALIZE    ║" << std::endl;
    std::cout << "╚════════════════════════════════════╝\n" << std::endl;
    
    numberOfPlayers = numPlayers;
    
    // Create game components
    deck = new Cards();
    deck->shuffleCards();
    
    round = new Round(numPlayers);
    table = new CenterTable(numPlayers);
    turnManager = new TurnManager();
    scoreCalculator = new ScoreCalculator();
    gameLogic = new GameLogic();
    moveHandler = new Move(gameLogic);  // Pass GameLogic to Move for suit validation
    
    // Create players
    std::cout << "Creating players..." << std::endl;
    for (int i = 0; i < numPlayers; i++) {
        PlayerSeat* player = new PlayerSeat();  // Auto-generates Bot names
        players.push_back(player);
        std::cout << "  " << player->getPlayerName() << " joined the game!" << std::endl;
    }
    
    // Set up turn manager with players
    turnManager->setPlayers(&players);
    
    isRunning = true;
    std::cout << "\nGame initialized with " << numPlayers << " players!" << std::endl;
    round->displayRoundInfo();
}

// Main game loop
void GameEngine::gameLoop() {
    std::cout << "\n╔════════════════════════════════════╗" << std::endl;
    std::cout << "║        GAME START!                 ║" << std::endl;
    std::cout << "╚════════════════════════════════════╝\n" << std::endl;
    
    // Pre-game: Determine who starts first
    preGame();
    
    while (isRunning && !checkGameEnd()) {
        setupRound();
        dealCards();
        collectPredictions();
        playRound();
        calculateScores();
        displayResults();
        
        // Move to next round
        round->nextRound();
        
        // Rotate starting player for next round
        if (!checkGameEnd()) {
            turnManager->rotateStartingPlayer();
        }
        
        // Check if game should end
        if (checkGameEnd()) {
            endGame();
        }
    }
}

// Pre-game: Determine starting player by dealing one card to each
void GameEngine::preGame() {
    std::cout << "\n╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║              PRE-GAME: DETERMINE STARTING PLAYER           ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════════╝\n" << std::endl;
    
    int attempts = 0;
    const int maxAttempts = 3;
    bool startingPlayerFound = false;
    int startingPlayerIndex = 0;
    
    while (attempts < maxAttempts && !startingPlayerFound) {
        attempts++;
        
        if (attempts > 1) {
            std::cout << "\n⚠️  Tie detected! Attempt " << attempts << " of " << maxAttempts << "...\n" << std::endl;
        }
        
        // Shuffle deck
        deck->shuffleCards();
        
        // Deal one card to each player
        std::cout << "Dealing one card to each player...\n" << std::endl;
        for (auto player : players) {
            player->drawFromDeck(deck);
        }
        
        // Display each player's card
        std::cout << "╔════════════════════════════════════╗" << std::endl;
        std::cout << "║        CARDS DEALT:                ║" << std::endl;
        std::cout << "╠════════════════════════════════════╣" << std::endl;
        
        std::vector<std::pair<int, std::string>> dealtCards;
        for (auto player : players) {
            if (player->getHandSize() > 0) {
                std::pair<int, std::string> card = player->getCardAt(0);
                dealtCards.push_back(card);
                
                std::cout << "║ " << player->getPlayerName() << ": [" 
                          << card.first << " " << card.second << "]";
                int padding = 22 - player->getPlayerName().length() 
                            - std::to_string(card.first).length() 
                            - card.second.length();
                for (int i = 0; i < padding; i++) std::cout << " ";
                std::cout << "║" << std::endl;
            }
        }
        std::cout << "╚════════════════════════════════════╝\n" << std::endl;
        
        // Find highest card
        int highestValue = -1;
        int highestCount = 0;
        startingPlayerIndex = 0;
        
        for (size_t i = 0; i < dealtCards.size(); i++) {
            if (dealtCards[i].first > highestValue) {
                highestValue = dealtCards[i].first;
                startingPlayerIndex = i;
                highestCount = 1;
            } else if (dealtCards[i].first == highestValue) {
                highestCount++;
            }
        }
        
        // Check if there's a tie
        if (highestCount == 1) {
            startingPlayerFound = true;
            std::cout << "🎯 " << players[startingPlayerIndex]->getPlayerName() 
                      << " has the highest card [" << highestValue << "]!" << std::endl;
            std::cout << "   " << players[startingPlayerIndex]->getPlayerName() 
                      << " will start the game!\n" << std::endl;
        } else {
            std::cout << "⚠️  Multiple players have the highest card [" << highestValue << "]" << std::endl;
        }
        
        // Clear players' hands for the actual game
        for (auto player : players) {
            player->clearHand();
        }
    }
    
    // If still no unique winner after max attempts, default to first player
    if (!startingPlayerFound) {
        std::cout << "\n⚠️  No unique highest card after " << maxAttempts << " attempts." << std::endl;
        std::cout << "   Defaulting to " << players[0]->getPlayerName() << " to start.\n" << std::endl;
        startingPlayerIndex = 0;
    }
    
    // Set the starting player in TurnManager
    turnManager->setStartingPlayer(startingPlayerIndex);
    
    std::cout << "════════════════════════════════════════════════════════════\n" << std::endl;
}

// Setup each round
void GameEngine::setupRound() {
    std::cout << "\n" << std::string(40, '=') << std::endl;
    std::cout << "  ROUND " << round->getCurrentRound() << " OF " << round->getNumberRounds() << std::endl;
    std::cout << std::string(40, '=') << "\n" << std::endl;
    
    // Clear table from previous round
    table->clearPlayedCards();
    table->clearTrump();
    
    // Reset tricks won for all players
    for (auto player : players) {
        player->resetTricksWon();
    }
    
    // Set number of plays for this round
    table->setNumberPlays(round->getCurrentRound());
    
    // Shuffle deck for new round
    deck->shuffleCards();
    
    // Reset turn to current starting player
    turnManager->resetTurn();
}

// Deal cards to all players
void GameEngine::dealCards() {
    std::cout << "Dealing " << round->getCurrentRound() << " card(s) to each player..." << std::endl;
    
    for (int card = 0; card < round->getCurrentRound(); card++) {
        for (auto player : players) {
            player->drawFromDeck(deck);
        }
    }
    
    std::cout << "Cards dealt!\n" << std::endl;
}

// Collect trick predictions from all players
void GameEngine::collectPredictions() {
    std::cout << "\n--- PREDICTION PHASE ---\n" << std::endl;
    
    // Check if this is the last round (no trump card)
    bool isLastRound = (round->getCurrentRound() == round->getNumberRounds());
    
    if (isLastRound) {
        std::cout << "⚠️  LAST ROUND - NO TRUMP! Follow suit rules apply.\n" << std::endl;
    } else {
        // Draw trump card BEFORE predictions (except last round)
        table->drawTrump(deck);
    }
    
    std::cout << "Starting with: " << turnManager->getCurrentPlayer()->getPlayerName() << "\n" << std::endl;
    
    int maxTricks = round->getCurrentRound();  // Max tricks possible this round
    
    // Each player predicts in turn order
    for (int i = 0; i < numberOfPlayers; i++) {
        PlayerSeat* currentPlayer = turnManager->getCurrentPlayer();
        
        // Get prediction from player (via Move class with error handling)
        int prediction = moveHandler->getTrickPrediction(currentPlayer, maxTricks);
        
        // Store prediction in PlayerSeat
        currentPlayer->setPrediction(prediction);
        
        // Move to next player
        turnManager->nextTurn();
    }
    
    if (!isLastRound) {
        table->displayCards();  // Show trump and empty table
    }

    // Reset turn back to starting player for the actual play
    turnManager->resetTurn();
    
    std::cout << std::endl;
}

// Play all tricks in the current round
void GameEngine::playRound() {
    std::cout << "\n--- PLAYING ROUND ---\n" << std::endl;
    
    int tricksToPlay = round->getCurrentRound();
    
    for (int trickNum = 1; trickNum <= tricksToPlay; trickNum++) {
        std::cout << "\n>> Trick " << trickNum << " of " << tricksToPlay << " <<" << std::endl;
        std::cout << "   Starting with: " << turnManager->getCurrentPlayer()->getPlayerName() << "\n" << std::endl;
        
        // Trump card remains the same for entire round (drawn in collectPredictions)
        // No need to draw trump here
        
        // Track which player index played each card (to map winner back correctly)
        std::vector<int> playerIndices;
        std::vector<PlayerSeat*> playersInOrder;
        
        // Each player plays a card in turn order
        for (int i = 0; i < numberOfPlayers; i++) {
            PlayerSeat* currentPlayer = turnManager->getCurrentPlayer();
            int currentPlayerIndex = turnManager->getCurrentIndex();
            
            currentPlayer->setTurn(true);
            
            // Execute move
            moveHandler->executeMove(currentPlayer, table);
            
            // Track this player's index and pointer in play order
            playerIndices.push_back(currentPlayerIndex);
            playersInOrder.push_back(currentPlayer);
            
            currentPlayer->setTurn(false);
            turnManager->nextTurn();
        }
        
        // All players have played - determine winner
        std::vector<std::pair<int, std::string>> cardsPlayed = table->getPlayedCards();
        std::pair<int, std::string> trumpCard = table->getTrumpCard();
        
        // determineTrickWinner returns index in cardsPlayed array (play order)
        int winnerPlayOrder = gameLogic->determineTrickWinner(cardsPlayed, trumpCard, playersInOrder);
        
        // Map back to actual player index in players array
        int actualWinnerIndex = -1;
        if (winnerPlayOrder >= 0 && winnerPlayOrder < numberOfPlayers) {
            actualWinnerIndex = playerIndices[winnerPlayOrder];
            players[actualWinnerIndex]->addTricksWon(1);
            std::cout << "🏆 " << players[actualWinnerIndex]->getPlayerName() 
                      << " wins the trick! (Total tricks: " 
                      << players[actualWinnerIndex]->getTricksWon() << ")\n" << std::endl;
        }
        
        // Clear the trick and set winner to start next trick (unless last trick)
        if (trickNum < tricksToPlay) {
            std::cout << "Trick complete! Clearing table...\n" << std::endl;
            table->clearPlayedCards();  // Only clear played cards, NOT trump
            
            // Winner of this trick starts the next trick
            if (actualWinnerIndex >= 0) {
                turnManager->setTurnIndex(actualWinnerIndex);
            }
        }
    }
}

// Calculate and update scores
void GameEngine::calculateScores() {
    std::cout << "\n--- CALCULATING SCORES ---\n" << std::endl;
    
    // Collect predictions and actual tricks
    std::vector<int> predictions;
    std::vector<int> actualTricks;
    
    for (auto player : players) {
        predictions.push_back(player->getCurrentPrediction());
        actualTricks.push_back(player->getTricksWon());
    }
    
    // Use ScoreCalculator to update scores
    scoreCalculator->updatePlayerScores(players, predictions, actualTricks);
    
    // Display updated scores
    std::cout << "\n--- UPDATED SCORES ---" << std::endl;
    for (auto player : players) {
        std::cout << player->getPlayerName() << ": " << player->getScore() << " points" << std::endl;
    }
    
    std::cout << std::endl;
}

// Display round/game results
void GameEngine::displayResults() {
    std::cout << "\n╔════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║                  ROUND RESULTS                         ║" << std::endl;
    std::cout << "╠════════════════════════════════════════════════════════╣" << std::endl;
    std::cout << "║  Player   | Predicted | Actual | Total Score           ║" << std::endl;
    std::cout << "╠════════════════════════════════════════════════════════╣" << std::endl;
    
    for (auto player : players) {
        std::cout << "║  " << player->getPlayerName();
        
        // Padding after name (8 chars for name column)
        int namePadding = 8 - player->getPlayerName().length();
        for (int i = 0; i < namePadding; i++) std::cout << " ";
        
        std::cout << " |     " << player->getCurrentPrediction() 
                  << "     |   " << player->getTricksWon() 
                  << "    |    " << player->getScore();
        
        // Padding for score
        int scorePadding = 18 - std::to_string(player->getScore()).length();
        for (int i = 0; i < scorePadding; i++) std::cout << " ";
        std::cout << "║" << std::endl;
    }
    
    std::cout << "╚════════════════════════════════════════════════════════╝\n" << std::endl;
}

// Check if game should end
bool GameEngine::checkGameEnd() const {
    return round->isGameEnd();
}

// End game and display final results
void GameEngine::endGame() {
    std::cout << "\n╔════════════════════════════════════╗" << std::endl;
    std::cout << "║         GAME OVER!                 ║" << std::endl;
    std::cout << "╠════════════════════════════════════╣" << std::endl;
    std::cout << "║       FINAL SCORES:                ║" << std::endl;
    std::cout << "╠════════════════════════════════════╣" << std::endl;
    
    // Find winner
    PlayerSeat* winner = nullptr;
    int highestScore = -1;
    
    for (auto player : players) {
        std::cout << "║ " << player->getPlayerName() << ": " << player->getScore() << " points";
        int padding = 27 - player->getPlayerName().length() - std::to_string(player->getScore()).length();
        for (int i = 0; i < padding; i++) std::cout << " ";
        std::cout << "║" << std::endl;
        
        if (player->getScore() > highestScore) {
            highestScore = player->getScore();
            winner = player;
        }
    }
    
    std::cout << "╠════════════════════════════════════╣" << std::endl;
    if (winner != nullptr) {
        std::cout << "║ WINNER: " << winner->getPlayerName();
        int padding = 26 - winner->getPlayerName().length();
        for (int i = 0; i < padding; i++) std::cout << " ";
        std::cout << "║" << std::endl;
    }
    std::cout << "╚════════════════════════════════════╝\n" << std::endl;
    
    isRunning = false;
}

// Cleanup resources
void GameEngine::cleanup() {
    std::cout << "Cleaning up game resources..." << std::endl;
    
    delete deck;
    delete table;
    delete round;
    delete turnManager;
    delete scoreCalculator;
    delete moveHandler;
    delete gameLogic;
    
    for (auto player : players) {
        delete player;
    }
    players.clear();
}

// Getters
bool GameEngine::isGameRunning() const {
    return isRunning;
}

int GameEngine::getNumberOfPlayers() const {
    return numberOfPlayers;
}
