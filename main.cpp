#include "src/engine/GameEngine.h"
#include <iostream>
#include <limits>

int main() {
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║                                                            ║" << std::endl;
    std::cout << "║              ✦  WIZARD CARD GAME  ✦                        ║" << std::endl;
    std::cout << "║                                                            ║" << std::endl;
    std::cout << "║              Welcome to the Wizard!                        ║" << std::endl;
    std::cout << "║                                                            ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════════╝" << std::endl;
    std::cout << "\n";
    
    int numPlayers = 0;
    
    // Get number of players
    while (numPlayers < 3 || numPlayers > 6) {
        std::cout << "Enter number of players (3-6): ";
        std::cin >> numPlayers;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input! Please enter a number.\n" << std::endl;
            numPlayers = 0;
            continue;
        }
        
        if (numPlayers < 3 || numPlayers > 6) {
            std::cout << "Error: Number of players must be between 3 and 6!\n" << std::endl;
        }
    }
    
    // Create game engine
    GameEngine game;
    
    // Initialize game with number of players
    game.initialize(numPlayers);
    
    // Start game loop
    game.gameLoop();
    
    std::cout << "\nThank you for playing Wizard Card Game!" << std::endl;
    std::cout << "╔════════════════════════════════════╗" << std::endl;
    std::cout << "║          GAME ENDED                ║" << std::endl;
    std::cout << "╚════════════════════════════════════╝\n" << std::endl;
    
    return 0;
}
