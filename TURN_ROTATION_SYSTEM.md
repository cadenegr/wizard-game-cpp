# Turn Rotation System - Implementation Summary

## Overview
Implemented a complete turn rotation system where the starting player rotates each round, and all game phases (predictions and card plays) follow proper turn order.

## How It Works

### Example with 3 Players (Bot2 wins preGame):

**Round 1:** Bot2 starts
- Prediction order: Bot2 → Bot3 → Bot1
- Play order: Bot2 → Bot3 → Bot1

**Round 2:** Bot3 starts (rotated)
- Prediction order: Bot3 → Bot1 → Bot2
- Play order: Bot3 → Bot1 → Bot2

**Round 3:** Bot1 starts (rotated)
- Prediction order: Bot1 → Bot2 → Bot3
- Play order: Bot1 → Bot2 → Bot3

**Round 4:** Bot2 starts (cycles back)
- And so on...

## Implementation Details

### TurnManager Changes (src/engine/TurnManager.h/cpp)

**New Private Member:**
```cpp
int startingPlayerIndex;  // Tracks who starts each round
```

**New Methods:**
```cpp
void setStartingPlayer(int index);    // Set initial starting player (from preGame)
void rotateStartingPlayer();          // Move to next starting player
int getStartingPlayerIndex() const;   // Get current starting player
```

**Modified Methods:**
```cpp
resetTurn();  // Now resets to startingPlayerIndex (not always 0)
```

### GameEngine Changes (src/engine/GameEngine.cpp)

**1. preGame()** (NEW)
- Deals one card to each player
- Displays all cards
- Finds highest card (handles ties with up to 3 retries)
- Calls `turnManager->setStartingPlayer(index)` with winner

**2. gameLoop()** (MODIFIED)
- Added `preGame()` call before main loop
- Added `turnManager->rotateStartingPlayer()` after each round completes

**3. setupRound()** (MODIFIED)
- Added `turnManager->resetTurn()` to reset to current starting player

**4. collectPredictions()** (MODIFIED)
- Now uses turn order instead of simple loop
- Shows which player starts predictions
- Resets turn after predictions complete

**5. playRound()** (MODIFIED)
- Shows which player starts each trick
- Resets turn to starting player between tricks

## Key Features

✅ **Pre-Game Phase**: Determines first starting player by highest card
✅ **Turn Order**: All players act in proper rotation
✅ **Round Rotation**: Starting player shifts each round
✅ **Cycle Support**: Automatically wraps around to first player
✅ **Visual Feedback**: Shows who starts each phase
✅ **Tie Handling**: Up to 3 retry attempts, defaults to Bot1

## Game Flow

1. **Initialize** → Create players
2. **preGame()** → Determine starting player (e.g., Bot2)
3. **Round 1:**
   - setupRound() → Reset to Bot2
   - collectPredictions() → Bot2, Bot3, Bot1 order
   - playRound() → Bot2, Bot3, Bot1 order for each trick
4. **Rotate** → rotateStartingPlayer() → Bot3 becomes starter
5. **Round 2:**
   - setupRound() → Reset to Bot3
   - collectPredictions() → Bot3, Bot1, Bot2 order
   - playRound() → Bot3, Bot1, Bot2 order
6. **Continue** until game ends

## Code Statistics

- **Files Modified**: 3 (TurnManager.h, TurnManager.cpp, GameEngine.cpp)
- **New Methods**: 4 (setStartingPlayer, rotateStartingPlayer, getStartingPlayerIndex, preGame)
- **Lines Added**: ~120 lines
- **Complexity**: O(1) for rotation, O(n) for preGame card dealing

## Testing

To verify the system works:
1. Run `./wizard_game`
2. Observe preGame phase showing dealt cards and winner
3. Watch prediction order in Round 1
4. After Round 1, see "Starting player rotated to: [NextPlayer]"
5. Verify Round 2 predictions start with rotated player
6. Confirm pattern continues throughout game

## Future Enhancements

- [ ] Allow winner of previous trick to start next trick (trump logic)
- [ ] Add visual indicator for current starting player
- [ ] Track rotation statistics
- [ ] Save/restore starting player position

---

**Status**: ✅ Complete and tested
**Build**: ✅ Compiles without errors
**Date**: October 3, 2025
