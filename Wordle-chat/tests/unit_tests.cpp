
#include <gtest/gtest.h>
#include "../src/wordle.h"

TEST(WordleUnitTests, ValidFiveLetterWord) {
    EXPECT_TRUE(Wordle::isValidWord("APPLE"));
}

TEST(WordleUnitTests, RejectsShortWord) {
    EXPECT_FALSE(Wordle::isValidWord("CAT"));
}

TEST(WordleUnitTests, RejectsLongWord) {
    EXPECT_FALSE(Wordle::isValidWord("BANANAS"));
}

TEST(WordleUnitTests, RejectsNumbers) {
    EXPECT_FALSE(Wordle::isValidWord("12345"));
}

TEST(WordleUnitTests, RejectsSpecialCharacters) {
    EXPECT_FALSE(Wordle::isValidWord("APP!E"));
}

TEST(WordleUnitTests, AcceptsDictionaryWord) {
    EXPECT_TRUE(Wordle::isAllowedWord("APPLE"));
}

TEST(WordleUnitTests, RejectsUnknownWord) {
    EXPECT_FALSE(Wordle::isAllowedWord("XXXXX"));
}

TEST(WordleUnitTests, DetectsCorrectLetters) {
    Wordle game("APPLE");

    auto result = game.checkGuess("APPLE");

    for (auto status : result) {
        EXPECT_EQ(status, LetterStatus::Correct);
    }
}

TEST(WordleUnitTests, DetectsIncorrectLetters) {
    Wordle game("APPLE");

    auto result = game.checkGuess("BRAIN");

    EXPECT_EQ(result[0], LetterStatus::Absent);
}

TEST(WordleUnitTests, DetectsWrongPosition) {
    Wordle game("APPLE");

    auto result = game.checkGuess("LEMON");

    EXPECT_EQ(result[0], LetterStatus::Present);
    EXPECT_EQ(result[1], LetterStatus::Present);
}

TEST(WordleUnitTests, CorrectGuessWinsGame) {
    Wordle game("APPLE");

    EXPECT_TRUE(game.submitGuess("APPLE"));
    EXPECT_TRUE(game.hasWon());
    EXPECT_TRUE(game.isGameOver());
}

TEST(WordleUnitTests, IncorrectGuessUsesAttempt) {
    Wordle game("APPLE");

    EXPECT_TRUE(game.submitGuess("GRAPE"));
    EXPECT_EQ(game.getAttempts(), 1);
}

TEST(WordleUnitTests, GameEndsAfterSixAttempts) {
    Wordle game("APPLE");

    for (int i = 0; i < 6; i++) {
        game.submitGuess("GRAPE");
    }

    EXPECT_TRUE(game.isGameOver());
    EXPECT_FALSE(game.hasWon());
}

TEST(WordleUnitTests, RemainingAttemptsAreCorrect) {
    Wordle game("APPLE");

    game.submitGuess("GRAPE");

    EXPECT_EQ(game.getRemainingAttempts(), 5);
}

TEST(WordleUnitTests, AnswerIsUppercase) {
    Wordle game("apple");

    EXPECT_EQ(game.getAnswer(), "APPLE");
}

TEST(WordleUnitTests, InvalidGuessDoesNotUseAttempt) {
    Wordle game("APPLE");

    EXPECT_FALSE(game.submitGuess("CAT"));
    EXPECT_EQ(game.getAttempts(), 0);
}

TEST(WordleUnitTests, RejectsGuessAfterGameEnds) {
    Wordle game("APPLE");

    game.submitGuess("APPLE");

    EXPECT_FALSE(game.submitGuess("GRAPE"));
}

