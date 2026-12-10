
#include "wordle.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>

Wordle::Wordle(const std::string& target)
    : answer(target), attempts(0), gameOver(false), won(false) {

    std::transform(answer.begin(), answer.end(), answer.begin(),
        [](unsigned char c) { return std::toupper(c); });

    if (!isValidWord(answer)) {
        throw std::invalid_argument("Answer must be exactly five letters.");
    }
}

bool Wordle::isValidWord(const std::string& word) {
    if (word.length() != 5) {
        return false;
    }

    for (unsigned char c : word) {
        if (!std::isalpha(c)) {
            return false;
        }
    }

    return true;
}

bool Wordle::isAllowedWord(const std::string& word) {
    if (!isValidWord(word)) {
        return false;
    }

    static const std::vector<std::string> dictionary = {
        "APPLE", "GRAPE", "BRAIN", "CHAIR", "PLANT",
        "WATER", "HOUSE", "MOUSE", "TRAIN", "CRANE",
        "SLATE", "STONE", "WORLD", "WORDS", "HELLO",
        "CLOUD", "LIGHT", "NIGHT", "SMILE", "DREAM",
        "SWEET", "BEACH", "HEART", "MONEY", "TIGER",
        "ZEBRA", "LEMON", "PEACH", "BLACK", "WHITE",
        "GREEN", "BROWN", "QUICK", "START", "GAMES",
        "AUDIO", "ROBOT", "MUSIC", "PIZZA", "BREAD"
    };

    std::string upper = word;

    std::transform(upper.begin(), upper.end(), upper.begin(),
        [](unsigned char c) { return std::toupper(c); });

    return std::find(dictionary.begin(), dictionary.end(), upper)
           != dictionary.end();
}

std::vector<LetterStatus> Wordle::checkGuess(
    const std::string& guess) {

    std::string upper = guess;

    std::transform(upper.begin(), upper.end(), upper.begin(),
        [](unsigned char c) { return std::toupper(c); });

    std::vector<LetterStatus> result(
        5, LetterStatus::Absent);

    std::vector<bool> used(5, false);

    // First pass: correct letters in correct positions.
    for (int i = 0; i < 5; i++) {
        if (upper[i] == answer[i]) {
            result[i] = LetterStatus::Correct;
            used[i] = true;
        }
    }

    // Second pass: correct letters in wrong positions.
    for (int i = 0; i < 5; i++) {
        if (result[i] == LetterStatus::Correct) {
            continue;
        }

        for (int j = 0; j < 5; j++) {
            if (!used[j] && upper[i] == answer[j]) {
                result[i] = LetterStatus::Present;
                used[j] = true;
                break;
            }
        }
    }

    return result;
}

bool Wordle::submitGuess(const std::string& guess) {
    if (gameOver || !isAllowedWord(guess)) {
        return false;
    }

    attempts++;

    std::string upper = guess;

    std::transform(upper.begin(), upper.end(), upper.begin(),
        [](unsigned char c) { return std::toupper(c); });

    if (upper == answer) {
        won = true;
        gameOver = true;
    }
    else if (attempts >= maxAttempts) {
        gameOver = true;
    }

    return true;
}

bool Wordle::hasWon() const {
    return won;
}

bool Wordle::isGameOver() const {
    return gameOver;
}

int Wordle::getAttempts() const {
    return attempts;
}

int Wordle::getRemainingAttempts() const {
    return maxAttempts - attempts;
}

std::string Wordle::getAnswer() const {
    return answer;
}
