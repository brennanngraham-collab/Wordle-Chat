
#include "chat.h"

#include <algorithm>
#include <iostream>
#include <random>
#include <vector>
#include <cctype>

void Chat::displayWelcome() {
    std::cout << "\n================================\n";
    std::cout << "       WORDLE CHAT - C++\n";
    std::cout << "================================\n";
    std::cout << "Welcome to Wordle Chat!\n";
    std::cout << "Guess the secret five-letter word.\n";
    std::cout << "You have six attempts.\n\n";

    std::cout << "GREEN  = Correct letter and position\n";
    std::cout << "YELLOW = Correct letter, wrong position\n";
    std::cout << "GRAY   = Letter is not in the word\n\n";
}

void Chat::displayMessage(const std::string& message) {
    std::cout << "\n[Wordle Bot]: " << message << "\n";
}

void Chat::displayFeedback(
    const std::string& guess,
    const std::vector<LetterStatus>& feedback) {

    std::cout << "[Wordle Bot]: ";

    for (size_t i = 0; i < guess.length(); i++) {
        switch (feedback[i]) {
            case LetterStatus::Correct:
                std::cout << "\033[42;30m "
                          << guess[i] << " \033[0m ";
                break;

            case LetterStatus::Present:
                std::cout << "\033[43;30m "
                          << guess[i] << " \033[0m ";
                break;

            case LetterStatus::Absent:
                std::cout << "\033[100;37m "
                          << guess[i] << " \033[0m ";
                break;
        }
    }

    std::cout << "\n";
}

void Chat::play() {
    static const std::vector<std::string> words = {
        "APPLE", "GRAPE", "BRAIN", "CHAIR",
        "PLANT", "WATER", "HOUSE", "MOUSE",
        "TRAIN", "CRANE", "SLATE", "STONE",
        "WORLD", "HELLO", "CLOUD", "LIGHT",
        "NIGHT", "SMILE", "DREAM", "BEACH"
    };

    std::random_device rd;
    std::mt19937 generator(rd());
    std::uniform_int_distribution<> distribution(
        0, static_cast<int>(words.size()) - 1
    );

    Wordle game(words[distribution(generator)]);

    displayWelcome();

    while (!game.isGameOver()) {
        std::cout << "\n[You]: Enter a five-letter word: ";

        std::string guess;
        std::cin >> guess;

        std::transform(guess.begin(), guess.end(),
            guess.begin(),
            [](unsigned char c) { return std::toupper(c); });

        if (!Wordle::isValidWord(guess)) {
            displayMessage(
                "Please enter exactly five letters."
            );
            continue;
        }

        if (!Wordle::isAllowedWord(guess)) {
            displayMessage(
                "That word is not in my dictionary. Try again!"
            );
            continue;
        }

        game.submitGuess(guess);

        displayFeedback(guess, game.checkGuess(guess));

        if (game.hasWon()) {
            displayMessage(
                "Congratulations! You guessed the word!"
            );
        }
        else if (game.isGameOver()) {
            displayMessage(
                "Game over! The word was " +
                game.getAnswer()
            );
        }
        else {
            displayMessage(
                "Attempts remaining: " +
                std::to_string(game.getRemainingAttempts())
            );
        }
    }
}
