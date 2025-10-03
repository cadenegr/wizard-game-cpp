#ifndef SCORECALCULATOR_H
#define SCORECALCULATOR_H

#include <vector>

// Forward declaration
class PlayerSeat;

class ScoreCalculator {
private:
    // Scoring constants
    static const int EXACT_PREDICTION_BONUS = 20;
    static const int CORRECT_TRICK_POINTS = 10;
    static const int WRONG_PENALTY = -10;

public:
    // Constructor
    ScoreCalculator();
    
    // Destructor
    ~ScoreCalculator();
    
    // Scoring methods
    int calculateRoundScore(int prediction, int actualTricks);
    void updatePlayerScores(std::vector<PlayerSeat*>& players, 
                           const std::vector<int>& predictions,
                           const std::vector<int>& actualTricks);
    
    // Winner determination
    PlayerSeat* determineWinner(std::vector<PlayerSeat*>& players);
    
    // Display score breakdown
    void displayScoreBreakdown(int prediction, int actualTricks, int score);
};

#endif
