
#ifndef CHAT_H
#define CHAT_H

#include "wordle.h"
#include <string>

class Chat {
public:
    static void displayWelcome();
    static void displayFeedback(
        const std::string& guess,
        const std::vector<LetterStatus>& feedback
    );

    static void displayMessage(const std::string& message);
    static void play();
};

#endif
