#include "ScoreCalculator.h"
#include "../core/PlayerSeat.h"
#include <iostream>
#include <algorithm>

// Constructor
ScoreCalculator::ScoreCalculator() {
    // Nothing to initialize
}

// Destructor
ScoreCalculator::~ScoreCalculator() {
    // Nothing to clean up
}

// Calculate score for a single round based on prediction vs actual tricks
int ScoreCalculator::calculateRoundScore(int prediction, int actualTricks) {
    if (prediction == actualTricks) {
        // Exact prediction: bonus + points per trick
        return EXACT_PREDICTION_BONUS + (actualTricks * CORRECT_TRICK_POINTS);
    } else {
        // Wrong prediction: penalty for each missed trick
        int difference = std::abs(prediction - actualTricks);
        return difference * WRONG_PENALTY;
    }
}

// Update all player scores based on predictions and actual tricks
void ScoreCalculator::updatePlayerScores(std::vector<PlayerSeat*>& players,
                                        const std::vector<int>& predictions,
                                        const std::vector<int>& actualTricks) {
    if (players.size() != predictions.size() || players.size() != actualTricks.size()) {
        std::cout << "Error: Mismatched vector sizes in updatePlayerScores!" << std::endl;
        return;
    }
    
    std::cout << "\n╔════════════════════════════════════╗" << std::endl;
    std::cout << "║      ROUND SCORE BREAKDOWN         ║" << std::endl;
    std::cout << "╚════════════════════════════════════╝\n" << std::endl;
    
    for (size_t i = 0; i < players.size(); i++) {
        int roundScore = calculateRoundScore(predictions[i], actualTricks[i]);
        players[i]->addScore(roundScore);
        
        displayScoreBreakdown(predictions[i], actualTricks[i], roundScore);
    }
}

// Determine winner (player with highest score)
PlayerSeat* ScoreCalculator::determineWinner(std::vector<PlayerSeat*>& players) {
    if (players.empty()) {
        return nullptr;
    }
    
    PlayerSeat* winner = players[0];
    int highestScore = winner->getScore();
    
    for (auto player : players) {
        if (player->getScore() > highestScore) {
            highestScore = player->getScore();
            winner = player;
        }
    }
    
    return winner;
}

// Display detailed score breakdown for a player
void ScoreCalculator::displayScoreBreakdown(int prediction, int actualTricks, int score) {
    std::cout << "  Prediction: " << prediction << " | Actual: " << actualTricks;
    
    if (prediction == actualTricks) {
        std::cout << " | ✓ EXACT! +" << score << " points" << std::endl;
    } else {
        int diff = std::abs(prediction - actualTricks);
        std::cout << " | ✗ Off by " << diff << " | " << score << " points" << std::endl;
    }
}
