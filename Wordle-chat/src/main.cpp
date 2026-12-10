
#include "chat.h"

#include <iostream>
#include <limits>

int main() {
    std::cout << "Starting Wordle Chat...\n";

    char playAgain = 'y';

    while (playAgain == 'y' || playAgain == 'Y') {
        Chat::play();

        std::cout << "\n[Wordle Bot]: Would you like to play again? (y/n): ";
        std::cin >> playAgain;
    }

    std::cout << "\n[Wordle Bot]: Thanks for playing!\n";

    return 0;
}
