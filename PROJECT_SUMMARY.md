# Wizard Game C++ - Project Summary

## 📁 Complete Project Structure

```
wizard-game-cpp/
├── Table.h              ✅ 3x3 grid workspace
├── Table.cpp
├── PlayerSeat.h         ✅ Player with hand (vector), score, turn
├── PlayerSeat.cpp
├── Cards.h              ✅ 60-card deck (vector) with shuffle
├── Cards.cpp
├── Trick.h              ✅ Player trick prediction (0-currentRound)
├── Trick.cpp
├── Round.h              ✅ Round management, game end tracking
├── Round.cpp
├── CenterTable.h        ✅ Trump card + played cards display
├── CenterTable.cpp
├── Move.h               ✅ Card selection and play logic
└── Move.cpp
```

## ✅ Recent Changes: Stack → Vector Migration

### Why Vector Instead of Stack?
- **Random access**: Can select any card by index
- **Flexibility**: Can insert/remove at any position
- **Display**: Easy to show all cards with numbering
- **Game logic**: Players need to choose specific cards, not just the top one

### Classes Updated:

#### 1. **Cards Class** (Cards.h & Cards.cpp)
- Changed from `std::stack<pair>` to `std::vector<pair>`
- `drawCard()` now uses `pop_back()` (draws from end)
- `peekTopCard()` now uses `back()` (look at end)
- `clearDeck()` now uses `clear()` (simpler)
- Still maintains 60 cards (0-14 in 4 suits: Blue, Red, Yellow, Green)

#### 2. **PlayerSeat Class** (PlayerSeat.h & PlayerSeat.cpp)
- Changed from `std::stack<pair>` to `std::vector<pair>`
- **New**: `removeCard(int index)` - Remove card at specific position
- **New**: `getCardAt(int index)` - Peek at card without removing
- `addCard()` now uses `push_back()`
- `clearHand()` now uses `clear()`
- `displayHand()` simplified - direct iteration over vector
- Hand still limited to max 20 cards

#### 3. **Move Class** (Move.cpp)
- Now properly uses card index from player choice
- `executeMove()` calls `player->removeCard(cardIndex)` with actual index
- Player can now choose any card from their hand (1-3, 1-5, etc.)
- After 3 errors, automatically selects first card (index 0)

## 🎮 Complete Game Flow

### Game Setup:
1. Create `Cards` deck → shuffle 60 cards
2. Create `Round(numberSeats)` → determines total rounds
3. Create `CenterTable(numberSeats)` → display area
4. Create `PlayerSeat` objects → players with hands
5. Create `Move` object → handles card plays

### Each Round:
1. `table.setNumberPlays(currentRound)`
2. Deal cards to each player: `player.drawFromDeck(&deck)`
3. `table.drawTrump(&deck)` → displays trump
4. For each player:
   - `player.setTurn(true)`
   - `move.executeMove(&player, &table)`:
     - Displays player's hand
     - Gets card choice (1-handSize)
     - Removes card from hand
     - Adds to CenterTable
     - Auto-displays updated table
5. When `table.isFull()` → all players have played
6. `table.clearRound()` → clear trump/cards, decrement plays
7. If `numberPlays != 0` → repeat from step 3
8. `round.nextRound()` → advance to next round

### Game End:
- When `currentRound > numberRounds`
- `round.isGameEnd()` returns true

## 📊 Card Data Structure

All cards use: `std::pair<int, std::string>`
- **First (int)**: Card number (0-14)
- **Second (string)**: Card suit ("Blue", "Red", "Yellow", "Green")

Example: `(7, "Blue")`, `(14, "Red")`, `(0, "Yellow")`

## 🎯 Key Features by Class

### Table
- 3x3 grid for future game objects
- `displayGrid()` shows current state

### PlayerSeat
- Auto Bot naming (Bot1, Bot2, ...)
- Hand management (draw, play, display)
- Score tracking
- Turn management

### Cards
- 60-card deck (4 suits × 15 cards)
- Shuffle with randomization
- Draw from top (end of vector)
- Track remaining cards

### Trick
- Player prediction (0 to currentRound)
- Validation based on round number
- Auto-default to 0 if invalid

### Round
- Seat-based round calculation:
  - 3 seats → 20 rounds
  - 4 seats → 15 rounds
  - 5 seats → 12 rounds
  - 6 seats → 10 rounds
- `nextRound()` advances game
- `gameEnd` flag when complete

### CenterTable
- Trump card display
- Played cards tracking (max = numberSeats)
- Beautiful formatted output
- Auto-display after each card played
- Deck size tracking

### Move
- Card selection with error handling
- 3 attempts before auto-select
- Validates player's turn
- Integrates hand → center table

## 🔧 Compilation

To compile the project:

```bash
cd wizard-game-cpp

# Compile all files
g++ -std=c++11 -c Table.cpp -o Table.o
g++ -std=c++11 -c PlayerSeat.cpp -o PlayerSeat.o
g++ -std=c++11 -c Cards.cpp -o Cards.o
g++ -std=c++11 -c Trick.cpp -o Trick.o
g++ -std=c++11 -c Round.cpp -o Round.o
g++ -std=c++11 -c CenterTable.cpp -o CenterTable.o
g++ -std=c++11 -c Move.cpp -o Move.o

# Link (once you have a main.cpp)
g++ -std=c++11 -o wizard_game *.o

# Run
./wizard_game
```

## 📝 Next Steps

To make the game playable, you'll need:
1. **main.cpp** - Game loop and initialization
2. **Game logic** - Win conditions, scoring rules
3. **AI players** - Bot decision making
4. **Input validation** - Robust error handling
5. **Save/Load** - Game state persistence

Ready to continue! 🎮✨
