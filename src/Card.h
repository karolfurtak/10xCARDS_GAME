#ifndef CARD_H
#define CARD_H

#include <string>
#include <vector>

class Card {
public:
    std::string id;
    std::string question;
    std::vector<std::string> answers;
    int correctAnswerIndex;
};

#endif // CARD_H
