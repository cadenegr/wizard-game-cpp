# GitHub Copilot Instructions - Wizard Card Game

This document provides comprehensive context for GitHub Copilot to understand and assist with the Wizard Card Game C++ project.

## Project Overview

**Project Type**: Console-based card game (Wizard trick-taking game)  
**Language**: C++11  
**Architecture**: Professional 3-layer architecture (Core/Engine/Input)  
**Status**: Fully playable console version complete  
**Development Approach**: Incremental, bottom-up class-by-class construction  

## Core Game Rules (Wizard Card Game)

### Basic Setup
- **Players**: 3-6 players (configured at game start)
- **Deck**: 60 cards total
  - 4 suits: Red, Blue, Green, Yellow
  - 15 cards per suit: 0 (Jester), 1-13 (regular), 14 (Wizard)
- **Rounds**: Varies by player count
  - 3 players → 20 rounds | 4 players → 15 rounds
  - 5 players → 12 rounds | 6 players → 10 rounds

### Card Hierarchy (Most Important Rule!)
```
Wizard (14) > Trump Suit Cards > Lead Suit Cards > Off-Suit Cards > Jester (0)
```

**Detailed Rules**:
1. **Wizard (14)**: Always wins unless multiple Wizards (first played wins)
2. **Trump Suit**: Beats non-trump cards (higher trump wins ties)
3. **Lead Suit**: First non-Jester card played sets lead suit; must be followed if possible
4. **Off-Suit**: Only wins if no lead/trump played
5. **Jester (0)**: Always loses unless all cards are Jesters

### Game Flow
1. **Pre-Game**: Each player draws 1 card; highest card determines starting player (3 retry attempts if tie)
2. **Each Round**:
   - Shuffle deck
   - Deal cards equal to current round number
   - Draw trump card (except last round: no trump)
   - **Prediction Phase**: Players predict tricks in turn order
   - **Playing Phase**: Play all tricks (winner leads next trick)
   - **Scoring**: Award points based on prediction accuracy
   - Rotate starting player for next round

### Trump Card Special Cases
- If trump card is **Wizard (14)** or **Jester (0)**: No trump suit for that round
- **Last Round**: No trump card is drawn (follow-suit only)

### Suit-Following Rules (Critical!)
- Players **MUST** follow lead suit if they have any card of that suit
- **Wizards and Jesters** can always be played (even if player has lead suit)
- If player has no lead suit cards, any card can be played
- **Important**: Wizards/Jesters of the lead suit DO count as having the lead suit

### Scoring Formula
```cpp
if (predicted == actual) {
    score = 20 + (tricks_won * 10);  // Exact prediction
} else {
    score = abs(predicted - actual) * -10;  // Wrong prediction penalty
}
```

## Architecture & Code Organization

### Directory Structure
```
wizard-game-cpp/
├── main.cpp                      # Entry point
├── Makefile                      # Build automation
├── src/
│   ├── core/                     # Data/state classes
│   │   ├── Cards.h/cpp           # Deck management
│   │   ├── PlayerSeat.h/cpp      # Player state
│   │   ├── CenterTable.h/cpp     # Display table
│   │   ├── Round.h/cpp           # Round tracking
│   │   ├── Trick.h/cpp           # Prediction validation
│   │   └── Table.h/cpp           # 3x3 grid (future use)
│   │
│   ├── engine/                   # Game logic
│   │   ├── GameEngine.h/cpp      # Main orchestrator
│   │   ├── GameLogic.h/cpp       # Wizard rules
│   │   ├── TurnManager.h/cpp     # Turn rotation
│   │   └── ScoreCalculator.h/cpp # Scoring
│   │
│   └── input/                    # User interaction
│       └── Move.h/cpp            # Card selection & validation
```

### Class Responsibilities

#### Core Layer (`src/core/`)

**Cards.h/cpp**
```cpp
class Cards {
    vector<pair<int, string>> deck;  // (value 0-14, suit)
    
    void shuffleCards();             // Random shuffle
    pair<int, string> drawCard();    // Pop from back
    bool hasCards() const;
    int getRemainingCards() const;
};
```
- Manages 60-card deck
- Stores as `vector<pair<int, string>>` where int=0-14, string=suit
- Uses `pop_back()` for drawing (efficient)

**PlayerSeat.h/cpp**
```cpp
class PlayerSeat {
    string playerName;                      // e.g., "Bot1", "Bot2"
    vector<pair<int, string>> hand;         // Player's current cards
    vector<int> predictionHistory;          // Predictions each round
    int tricksWon;                          // Current round tricks
    int score;                              // Total game score
    bool turn;                              // Is it this player's turn?
    
    void drawFromDeck(Cards* deck);
    void setPrediction(int prediction);
    int getCurrentPrediction() const;
    void addTricksWon(int tricks);
    void resetTricksWon();
    pair<int, string> removeCard(int index);
    void displayHand() const;
};
```
- Represents a player in the game
- Auto-generates names: "Bot1", "Bot2", etc.
- Tracks predictions per round in vector
- Hand uses vector for random access

**CenterTable.h/cpp**
```cpp
class CenterTable {
    pair<int, string> trumpCard;            // Current trump (-1, "None" if no trump)
    vector<pair<int, string>> cardsDisplayed;  // Cards played this trick
    vector<string> playerNames;             // Parallel to cardsDisplayed
    int numberSeats;
    int numberPlays;
    int numberCards;
    
    void drawTrump(Cards* deck);
    void addPlayedCard(const pair<int, string>& card, const string& playerName);
    void clearPlayedCards();                // Clear played cards only
    void clearTrump();
    void displayCards() const;              // Shows trump, lead suit, played cards
    const vector<pair<int, string>>& getPlayedCards() const;
    const vector<string>& getPlayerNames() const;
};
```
- Displays center table with Trump, Lead Suit, Played Cards
- `displayCards()` automatically called after each card played
- Lead suit determined from first non-Jester card
- **Important**: Uses `clearPlayedCards()` between tricks (NOT `clearRound()`)

**Round.h/cpp**
```cpp
class Round {
    int currentRound;
    int numberRounds;      // Calculated from player count
    
    void nextRound();
    bool isGameEnd() const;
};
```
- Tracks round progression
- Calculates total rounds: `numberRounds = 60 / numPlayers`

**Trick.h/cpp**
- Validates predictions (0 to currentRound)
- Mostly superseded by PlayerSeat.predictionHistory

**Table.h/cpp**
- 3x3 grid workspace (future expansion)
- Not currently used in gameplay

#### Engine Layer (`src/engine/`)

**GameEngine.h/cpp** (Main Orchestrator)
```cpp
class GameEngine {
    Cards* deck;
    Round* round;
    CenterTable* table;
    TurnManager* turnManager;
    ScoreCalculator* scoreCalculator;
    Move* moveHandler;
    GameLogic* gameLogic;
    vector<PlayerSeat*> players;
    int numberOfPlayers;
    
    void initialize(int numPlayers);
    void preGame();                    // Determine starting player
    void gameLoop();                   // Main game loop
    void setupRound();                 // Prepare for new round
    void dealCards();                  // Deal cards to all players
    void collectPredictions();         // Get predictions in turn order
    void playRound();                  // Play all tricks in round
    void calculateScores();            // Update scores
    void displayResults();             // Show round results
};
```

**Key Methods**:
- `preGame()`: Deal 1 card to each player, highest card determines starter (3 retry attempts)
- `collectPredictions()`: Draw trump (if not last round), collect predictions in turn order
- `playRound()`: 
  ```cpp
  // Track player indices in play order
  vector<int> playerIndices;
  vector<PlayerSeat*> playersInOrder;
  
  // Players play cards
  for (each player in turn order) {
      playerIndices.push_back(currentPlayerIndex);
      playersInOrder.push_back(currentPlayer);
      // ...play card
  }
  
  // Determine winner
  int winnerPlayOrder = gameLogic->determineTrickWinner(cardsPlayed, trumpCard, playersInOrder);
  int actualWinnerIndex = playerIndices[winnerPlayOrder];  // Map back to players array
  
  // Winner leads next trick
  if (trickNum < tricksToPlay) {
      table->clearPlayedCards();  // NOT clearRound()!
      turnManager->setTurnIndex(actualWinnerIndex);
  }
  ```

**GameLogic.h/cpp** (Wizard Rules Implementation)
```cpp
class GameLogic {
    int determineTrickWinner(
        const vector<pair<int, string>>& cardsPlayed,
        const pair<int, string>>& trumpCard,
        const vector<PlayerSeat*>& playersInOrder
    ) const;
    
    bool isBetterCard(
        const pair<int, string>& card1,
        const pair<int, string>& card2,
        const string& trumpSuit,
        const string& leadSuit
    ) const;
    
    bool isValidMove(
        const pair<int, string>& card,
        const vector<pair<int, string>>& playerHand,
        const string& leadSuit
    ) const;
    
    bool hasLeadSuit(
        const vector<pair<int, string>>& playerHand,
        const string& leadSuit
    ) const;
    
    string getTrumpSuit(const pair<int, string>& trumpCard) const;
};
```

**Critical Logic**:
- `getTrumpSuit()`: Returns "None" if trump is Wizard/Jester
- `hasLeadSuit()`: Checks if player has ANY card of lead suit (including Wizards/Jesters)
- `isValidMove()`: 
  - Wizard/Jester always valid
  - If no lead suit cards: any card valid
  - If has lead suit: must play lead suit
- `determineTrickWinner()`: Returns index in cardsPlayed array (play order)

**TurnManager.h/cpp**
```cpp
class TurnManager {
    vector<PlayerSeat*>* players;
    int currentPlayerIndex;
    int startingPlayerIndex;  // Rotates each round
    int totalPlayers;
    
    void nextTurn();                    // Circular: (index+1) % totalPlayers
    void resetTurn();                   // Reset to startingPlayerIndex
    void setTurnIndex(int index);       // Set specific player (for trick winner)
    void setStartingPlayer(int index);  // Set who starts (from preGame)
    void rotateStartingPlayer();        // Move to next starting player
    PlayerSeat* getCurrentPlayer() const;
    int getCurrentIndex() const;
};
```

**TurnScoreCalculator.h/cpp**
```cpp
class ScoreCalculator {
    int calculateRoundScore(int predicted, int actual) const;
    void updatePlayerScores(
        vector<PlayerSeat*>& players,
        const vector<int>& predictions,
        const vector<int>& actualTricks
    );
    PlayerSeat* determineWinner(const vector<PlayerSeat*>& players) const;
};
```

#### Input Layer (`src/input/`)

**Move.h/cpp**
```cpp
class Move {
    int errorCount;
    GameLogic* gameLogic;  // Uses GameLogic for suit validation
    
    bool executeMove(PlayerSeat* player, CenterTable* table);
    int getCardChoice(PlayerSeat* player, CenterTable* table);
    int getTrickPrediction(PlayerSeat* player, int maxTricks);
    
private:
    int getPlayerInput(int maxChoice);
    int getFirstValidCard(PlayerSeat* player, const string& leadSuit) const;
};
```

**Key Features**:
- **3-error limit**: After 3 invalid inputs, automatically selects first valid card
- **Suit validation**: Uses `GameLogic::isValidMove()` to check if card follows suit
- **Lead suit detection**: Finds first non-Jester from CenterTable.getPlayedCards()
- **Auto-fallback**: `getFirstValidCard()` finds first valid card using GameLogic

## Common Patterns & Conventions

### Data Structures
```cpp
// Card representation
pair<int, string> card;  // e.g., {14, "Blue"} = Wizard of Blue
card.first;              // Value (0=Jester, 1-13=regular, 14=Wizard)
card.second;             // Suit ("Red", "Blue", "Green", "Yellow")

// Special cards
isWizard(card):  card.first == 14
isJester(card):  card.first == 0
```

### Error Handling
- User input: 3 attempts before auto-selection
- Invalid moves: Clear error messages with attempts remaining
- Deck empty: Check `hasCards()` before drawing

### Naming Conventions
- Classes: PascalCase (e.g., `GameEngine`, `PlayerSeat`)
- Methods: camelCase (e.g., `getCardChoice`, `determineTrickWinner`)
- Members: camelCase (e.g., `playerName`, `tricksWon`)
- Constants: ALL_CAPS (not heavily used)

### Memory Management
- All game objects created with `new` in GameEngine
- Cleaned up in GameEngine destructor
- Forward declarations used extensively to avoid circular dependencies

## Critical Bug Fixes Applied

### 1. Trump Card Persistence
**Problem**: Trump disappeared after first trick  
**Cause**: Called `table->clearRound()` which cleared trump  
**Fix**: Use `table->clearPlayedCards()` between tricks  
**Location**: `GameEngine::playRound()` line ~324

### 2. Winner Index Mapping
**Problem**: Wrong player awarded trick when starting player wasn't Player 1  
**Cause**: `determineTrickWinner()` returned play order index, used directly on players array  
**Fix**: Track `playerIndices` vector to map play order back to players array  
**Location**: `GameEngine::playRound()` line ~285-315

### 3. Trick Winner Leads Next Trick
**Problem**: Starting player always led tricks (should be winner)  
**Cause**: Called `turnManager->resetTurn()` after each trick  
**Fix**: Set turn to actual winner: `turnManager->setTurnIndex(actualWinnerIndex)`  
**Location**: `GameEngine::playRound()` line ~328

### 4. Suit-Following Validation
**Problem**: Players could play off-suit when they had lead suit  
**Cause**: Custom validation logic was incomplete  
**Fix**: Integrated with `GameLogic::isValidMove()` for centralized rule enforcement  
**Location**: `Move::getCardChoice()`, uses `GameLogic` reference

### 5. Wizard/Jester Suit Counting
**Problem**: Player with Wizard of lead suit could play off-suit  
**Cause**: `hasLeadSuit()` excluded Wizards/Jesters  
**Fix**: Count ALL cards of lead suit (Wizards/Jesters can still be played)  
**Location**: `GameLogic::hasLeadSuit()` line ~174

## Future Development Roadmap

### Phase 1: AI Opponents (Next Priority)
- Implement bot AI with different difficulty levels
- Basic: Random valid moves
- Medium: Simple heuristics (count high cards, follow trump)
- Advanced: Probability-based prediction and card play

### Phase 2: Network Multiplayer
- REST API backend (consider Crow C++ or FastAPI Python)
- WebSocket for real-time updates
- Player authentication and lobby system

### Phase 3: Web Frontend
- React-based UI
- Real-time game state updates
- Mobile-responsive design

### Phase 4: Advanced Features
- Game replay and statistics
- Save/load game state
- Tournament mode
- Custom house rules

## Build & Development

### Build Commands
```bash
make          # Compile project
make rebuild  # Clean and recompile
make run      # Compile and run
make clean    # Remove build artifacts
```

### Compiler Flags
```makefile
CXXFLAGS = -std=c++11 -Wall -Wextra
```
- Strict warnings enabled
- C++11 for modern features (auto, range-for, etc.)

### Testing Approach
- Manual playtesting throughout development
- Edge case testing (all Jesters, all Wizards, trump edge cases)
- No automated test framework (future addition)

## Code Style Guidelines

### When Adding New Features
1. **Follow Existing Architecture**: Respect core/engine/input separation
2. **Single Responsibility**: Each class should have one clear purpose
3. **Use GameLogic**: Don't duplicate rule checking logic
4. **Error Handling**: 3-error limit with clear messages
5. **Display Updates**: Update `CenterTable::displayCards()` if adding new info

### Common Pitfalls to Avoid
1. ❌ Don't call `clearRound()` between tricks (clears trump!)
2. ❌ Don't use play order index directly on players array (map it first!)
3. ❌ Don't forget to track `playerIndices` when looping through turns
4. ❌ Don't exclude Wizards/Jesters from suit checks (they count as having the suit)
5. ❌ Don't reset turn to starting player after tricks (winner leads!)

### When to Use Each Turn Method
```cpp
turnManager->resetTurn();           // Start of new round (go to startingPlayerIndex)
turnManager->setTurnIndex(winnerIndex);  // After trick (winner leads next)
turnManager->nextTurn();            // Advance to next player in order
turnManager->rotateStartingPlayer();     // End of round (shift starting player)
```

## Documentation References

- **README.md**: User-facing documentation with game rules and usage
- **PROJECT_SUMMARY.md**: Original class-by-class documentation
- **TURN_ROTATION_SYSTEM.md**: Detailed turn management explanation
- **TRICK_PREDICTION_SYSTEM.md**: Prediction and scoring details
- **GAME_LOGIC_SYSTEM.md**: Winner determination and card comparison rules

## Quick Reference: Key Methods

### GameEngine Flow
```cpp
initialize(numPlayers) → preGame() → gameLoop() {
    while (!round->isGameEnd()) {
        setupRound();
        dealCards();
        collectPredictions();
        playRound();
        calculateScores();
        displayResults();
        round->nextRound();
        turnManager->rotateStartingPlayer();
    }
}
```

### Card Selection Flow
```cpp
Move::executeMove() {
    player->displayHand();
    int index = getCardChoice(player, table);  // Validates suit
    pair<int, string> card = player->removeCard(index);
    table->addPlayedCard(card, player->getPlayerName());
}
```

### Trick Winner Flow
```cpp
GameLogic::determineTrickWinner(cardsPlayed, trumpCard, playersInOrder) {
    // Find lead suit (first non-Jester)
    // Compare all cards using isBetterCard()
    // Return winner index (in play order)
}
```

---

## Summary for Copilot

When working on this project:
1. **Understand the 3-layer architecture**: Core (data) / Engine (logic) / Input (UI)
2. **Know the card hierarchy**: Wizard > Trump > Lead > Off-suit > Jester
3. **Remember the bug fixes**: Trump persistence, winner mapping, turn management
4. **Use GameLogic for rules**: Don't duplicate validation logic
5. **Follow the patterns**: Error handling, display updates, turn management
6. **Test edge cases**: All Jesters, all Wizards, last round (no trump)

This is a **professional-quality, production-ready** console game with room to expand into multiplayer, AI, and web interfaces.
