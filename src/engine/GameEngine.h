#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <vector>

// Forward declarations
class Cards;
class PlayerSeat;
class CenterTable;
class Round;
class TurnManager;
class ScoreCalculator;
class Move;
class GameLogic;

class GameEngine {
private:
    // Game components
    Cards* deck;
    std::vector<PlayerSeat*> players;
    CenterTable* table;
    Round* round;
    TurnManager* turnManager;
    ScoreCalculator* scoreCalculator;
    Move* moveHandler;
    GameLogic* gameLogic;
    
    // Game state
    bool isRunning;
    int numberOfPlayers;
    
public:
    // Constructor & Destructor
    GameEngine();
    ~GameEngine();
    
    // Main game flow
    void initialize(int numPlayers);     // Setup game
    void gameLoop();                      // Main game loop
    void cleanup();                       // Cleanup resources
    
    // Game phases
    void preGame();                       // Pre-game: determine starting player
    void setupRound();                    // Setup each round
    void dealCards();                     // Deal cards to players
    void collectPredictions();            // Get trick predictions from players
    void playRound();                     // Play all tricks in round
    void calculateScores();               // Calculate and update scores
    void displayResults();                // Show round/game results
    
    // Game state checks
    bool checkGameEnd() const;
    void endGame();
    
    // Getters
    bool isGameRunning() const;
    int getNumberOfPlayers() const;
};

#endif // GAMEENGINE_H
