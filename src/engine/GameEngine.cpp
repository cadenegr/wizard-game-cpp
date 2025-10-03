#include "GameEngine.h"
#include "../core/Cards.h"
#include "../core/PlayerSeat.h"
#include "../core/CenterTable.h"
#include "../core/Round.h"
#include "../core/Trick.h"
#include "TurnManager.h"
#include "ScoreCalculator.h"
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
    moveHandler = new Move();
    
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
    
    while (isRunning && !checkGameEnd()) {
        setupRound();
        dealCards();
        collectPredictions();
        playRound();
        calculateScores();
        displayResults();
        
        // Move to next round
        round->nextRound();
        
        // Check if game should end
        if (checkGameEnd()) {
            endGame();
        }
    }
}

// Setup each round
void GameEngine::setupRound() {
    std::cout << "\n" << std::string(40, '=') << std::endl;
    std::cout << "  ROUND " << round->getCurrentRound() << " OF " << round->getNumberRounds() << std::endl;
    std::cout << std::string(40, '=') << "\n" << std::endl;
    
    // Clear table from previous round
    table->clearPlayedCards();
    table->clearTrump();
    
    // Set number of plays for this round
    table->setNumberPlays(round->getCurrentRound());
    
    // Shuffle deck for new round
    deck->shuffleCards();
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
    
    for (auto player : players) {
        // For now, simple prediction (in future, add AI or player input)
        int prediction = 0;  // Default prediction
        std::cout << player->getPlayerName() << " predicts: " << prediction << " tricks" << std::endl;
        
        // Store prediction in Trick object (you may want to add Trick to PlayerSeat)
    }
    
    std::cout << std::endl;
}

// Play all tricks in the current round
void GameEngine::playRound() {
    std::cout << "\n--- PLAYING ROUND ---\n" << std::endl;
    
    int tricksToPlay = round->getCurrentRound();
    
    for (int trickNum = 1; trickNum <= tricksToPlay; trickNum++) {
        std::cout << "\n>> Trick " << trickNum << " of " << tricksToPlay << " <<\n" << std::endl;
        
        // Draw trump card
        table->drawTrump(deck);
        
        // Each player plays a card
        for (int i = 0; i < numberOfPlayers; i++) {
            PlayerSeat* currentPlayer = turnManager->getCurrentPlayer();
            currentPlayer->setTurn(true);
            
            // Execute move
            moveHandler->executeMove(currentPlayer, table);
            
            currentPlayer->setTurn(false);
            turnManager->nextTurn();
        }
        
        // All players have played - clear the round
        if (trickNum < tricksToPlay) {
            std::cout << "\nTrick complete! Clearing table...\n" << std::endl;
            table->clearRound();
        }
    }
}

// Calculate and update scores
void GameEngine::calculateScores() {
    std::cout << "\n--- CALCULATING SCORES ---\n" << std::endl;
    
    // For now, simple scoring (add 10 points per round)
    // In future, implement proper Wizard scoring logic
    for (auto player : players) {
        player->addScore(10);
        std::cout << player->getPlayerName() << " score: " << player->getScore() << std::endl;
    }
    
    std::cout << std::endl;
}

// Display round/game results
void GameEngine::displayResults() {
    std::cout << "\n╔════════════════════════════════════╗" << std::endl;
    std::cout << "║       ROUND RESULTS                ║" << std::endl;
    std::cout << "╠════════════════════════════════════╣" << std::endl;
    
    for (auto player : players) {
        std::cout << "║ " << player->getPlayerName() << ": " << player->getScore() << " points";
        int padding = 27 - player->getPlayerName().length() - std::to_string(player->getScore()).length();
        for (int i = 0; i < padding; i++) std::cout << " ";
        std::cout << "║" << std::endl;
    }
    
    std::cout << "╚════════════════════════════════════╝\n" << std::endl;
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
