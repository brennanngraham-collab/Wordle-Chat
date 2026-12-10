
#ifndef WORDLE_H
#define WORDLE_H

#include <string>
#include <vector>

enum class LetterStatus {
    Correct,
    Present,
    Absent
};

class Wordle {
private:
    std::string answer;
    int attempts;
    const int maxAttempts = 6;
    bool gameOver;
    bool won;

public:
    explicit Wordle(const std::string& target);

    static bool isValidWord(const std::string& word);
    static bool isAllowedWord(const std::string& word);

    std::vector<LetterStatus> checkGuess(const std::string& guess);

    bool submitGuess(const std::string& guess);

    bool hasWon() const;
    bool isGameOver() const;
    int getAttempts() const;
    int getRemainingAttempts() const;
    std::string getAnswer() const;
};

#endif
