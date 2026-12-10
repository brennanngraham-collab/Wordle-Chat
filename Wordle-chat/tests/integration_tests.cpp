
#include <gtest/gtest.h>
#include "../src/wordle.h"

TEST(WordleIntegrationTests, NewGameStartsCorrectly) {
    Wordle game("APPLE");

    EXPECT_FALSE(game.isGameOver());
    EXPECT_FALSE(game.hasWon());
    EXPECT_EQ(game.getAttempts(), 0);
    EXPECT_EQ(game.getRemainingAttempts(), 6);
}

TEST(WordleIntegrationTests, ValidGuessUpdatesGame) {
    Wordle game("APPLE");

    EXPECT_TRUE(game.submitGuess("GRAPE"));
    EXPECT_EQ(game.getAttempts(), 1);
    EXPECT_EQ(game.getRemainingAttempts(), 5);
}

TEST(WordleIntegrationTests, InvalidGuessDoesNotChangeGame) {
    Wordle game("APPLE");

    EXPECT_FALSE(game.submitGuess("XYZ"));
    EXPECT_EQ(game.getAttempts(), 0);
    EXPECT_FALSE(game.isGameOver());
}

TEST(WordleIntegrationTests, WinningGuessEndsGame) {
    Wordle game("APPLE");

    EXPECT_TRUE(game.submitGuess("APPLE"));
    EXPECT_TRUE(game.hasWon());
    EXPECT_TRUE(game.isGameOver());
}

TEST(WordleIntegrationTests, SixIncorrectGuessesEndGame) {
    Wordle game("APPLE");

    for (int i = 0; i < 6; i++) {
        EXPECT_TRUE(game.submitGuess("GRAPE"));
    }

    EXPECT_TRUE(game.isGameOver());
    EXPECT_FALSE(game.hasWon());
    EXPECT_EQ(game.getAttempts(), 6);
}

TEST(WordleIntegrationTests, CannotGuessAfterWinning) {
    Wordle game("APPLE");

    game.submitGuess("APPLE");

    EXPECT_FALSE(game.submitGuess("GRAPE"));
    EXPECT_EQ(game.getAttempts(), 1);
}

TEST(WordleIntegrationTests, FeedbackMatchesSubmittedGuess) {
    Wordle game("APPLE");

    game.submitGuess("APPLE");

    auto feedback = game.checkGuess("APPLE");

    ASSERT_EQ(feedback.size(), 5);

    for (auto status : feedback) {
        EXPECT_EQ(status, LetterStatus::Correct);
    }
}
