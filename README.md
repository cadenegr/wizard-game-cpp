# Wizard Card Game - C++ Console Version

A complete implementation of the Wizard card game in C++ with a clean, professional architecture designed for future web conversion.

## 🎮 Game Overview

Wizard is a trick-taking card game where players predict how many tricks they will win each round. The game progresses through multiple rounds with varying numbers of cards, and players earn points based on the accuracy of their predictions.

### Game Rules
- **Players**: 3-6 players
- **Deck**: 60 cards (4 suits × 15 cards numbered 0-14)
- **Rounds**: Variable based on player count
  - 3 players: 20 rounds
  - 4 players: 15 rounds
  - 5 players: 12 rounds
  - 6 players: 10 rounds
- **Scoring**:
  - Exact prediction: 20 points + (10 × tricks won)
  - Incorrect prediction: -10 points per trick off

## 🏗️ Project Structure

```
wizard-game-cpp/
├── main.cpp                    # Entry point
├── Makefile                    # Build configuration
├── PROJECT_SUMMARY.md          # Detailed class documentation
├── README.md                   # This file
│
├── src/
│   ├── core/                   # Core game classes
│   │   ├── Cards.h/cpp         # Deck management (60-card deck)
│   │   ├── PlayerSeat.h/cpp    # Player state and hand management
│   │   ├── Table.h/cpp         # 3x3 grid game workspace
│   │   ├── Trick.h/cpp         # Player predictions
│   │   ├── Round.h/cpp         # Round progression logic
│   │   └── CenterTable.h/cpp   # Trump card and played cards display
│   │
│   ├── engine/                 # Game orchestration
│   │   ├── GameEngine.h/cpp    # Main game loop controller
│   │   ├── TurnManager.h/cpp   # Player turn rotation
│   │   └── ScoreCalculator.h/cpp # Scoring and winner determination
│   │
│   └── input/                  # User interaction
│       └── Move.h/cpp          # Card selection with error handling
```

## 🚀 Quick Start

### Prerequisites
- C++11 compatible compiler (g++)
- Make (for building)

### Building the Game

```bash
# Build the game
make

# Build and run
make run

# Clean build files
make clean

# Rebuild from scratch
make rebuild
```

### Running the Game

After building, run:
```bash
./wizard_game
```

## 🎯 Architecture Highlights

### Separation of Concerns
- **Core**: Pure game logic and state management
- **Engine**: Game flow orchestration and rules enforcement
- **Input**: User interaction and move validation

### Key Design Decisions
1. **Vector over Stack**: Changed from `std::stack` to `std::vector` for flexible card access
2. **Forward Declarations**: Used to minimize header dependencies
3. **Auto Bot Naming**: Static counter for automatic bot player naming (Bot1, Bot2, etc.)
4. **3-Error Limit**: Move class allows 3 invalid attempts before auto-selecting

### Class Relationships

```
GameEngine (orchestrator)
    ├── Cards (deck)
    ├── PlayerSeat[] (players)
    ├── CenterTable (display)
    ├── Round (progression)
    ├── TurnManager (turns)
    ├── ScoreCalculator (scoring)
    └── Move (input)
```

## 📦 Core Classes

### Cards
Manages the 60-card deck with shuffle and draw functionality.
- **Data Structure**: `vector<pair<int, string>>`
- **Key Methods**: `shuffleCards()`, `drawCard()`, `cardsLeft()`

### PlayerSeat
Represents a player with hand management and scoring.
- **Attributes**: name, hand (vector), score, turn state
- **Key Methods**: `drawFromDeck()`, `removeCard()`, `displayHand()`

### CenterTable
Displays trump card and tracks played cards for each trick.
- **Key Methods**: `drawTrump()`, `addPlayedCard()`, `displayCards()`, `clearRound()`

### Round
Manages round progression and calculates total rounds.
- **Key Methods**: `nextRound()`, `isGameEnd()`, `displayRoundInfo()`

### Trick
Handles player predictions with validation.
- **Key Methods**: `setPlayerChoice()`, `getPlayerChoice()`

## 🎮 Engine Classes

### GameEngine
Main game orchestrator controlling the entire game flow.
- **Key Methods**: 
  - `initialize(numPlayers)` - Set up game components
  - `gameLoop()` - Main game execution loop
  - `setupRound()` - Prepare each round
  - `dealCards()` - Distribute cards to players
  - `playRound()` - Execute all tricks in a round
  - `calculateScores()` - Update player scores
  - `endGame()` - Display final results

### TurnManager
Manages player turn rotation and order.
- **Key Methods**: `nextTurn()`, `getCurrentPlayer()`, `resetTurn()`

### ScoreCalculator
Handles all scoring logic and winner determination.
- **Scoring Logic**:
  - Exact prediction: `20 + (tricks × 10)`
  - Wrong prediction: `difference × -10`
- **Key Methods**: `calculateRoundScore()`, `determineWinner()`

## 🎲 Game Flow

1. **Initialization**: Create players, deck, game components
2. **Round Setup**: Shuffle deck, display round info
3. **Deal Cards**: Distribute cards based on current round number
4. **Predictions**: Each player predicts tricks (currently default 0)
5. **Play Round**: 
   - Draw trump card
   - Each player plays a card
   - Display all played cards
   - Repeat for all tricks in round
6. **Score Calculation**: Update scores based on predictions vs actual
7. **Next Round**: Continue until all rounds complete
8. **Game End**: Display final scores and winner

## 🔧 Future Enhancements

### Phase 1: Console Improvements
- [ ] Implement proper trick winner determination
- [ ] Add AI for bot predictions
- [ ] Implement trump suit logic
- [ ] Add card comparison for trick winners
- [ ] Save/load game state

### Phase 2: Web Conversion (Planned Architecture)
- **Backend**: C++ REST API (Crow framework)
  - Expose game state via JSON endpoints
  - WebSocket for real-time updates
- **Frontend**: React + TypeScript
  - Visual card display
  - Animated card playing
  - Multiplayer lobby system

## 📝 Development Notes

### Build System
- Uses Makefile for compilation
- Compiles all `.cpp` files in `src/` subdirectories
- Generates `wizard_game` executable

### Compilation Flags
- `-std=c++11`: C++11 standard
- `-Wall -Wextra`: All warnings enabled

### Testing
Currently, testing is manual through gameplay. Future plans include:
- Unit tests for core game logic
- Integration tests for game flow
- End-to-end testing framework

## 🐛 Known Issues
- Predictions are currently hardcoded to 0 (needs AI/input)
- Trick winner determination not yet implemented
- Trump suit not affecting card values
- No proper card comparison logic

## 📄 License
This project is for educational purposes.

## 🤝 Contributing
This is a personal learning project. Feel free to fork and experiment!

## 📧 Contact
For questions or suggestions, please open an issue in the repository.

---

**Built with ❤️ using C++11**
