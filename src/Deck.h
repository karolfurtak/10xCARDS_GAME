#ifndef DECK_H
#define DECK_H

#include <string>
#include <vector>
#include "Card.h"
#include <random>

class Deck {
public:
    std::string name;
    std::vector<Card> cards;

    bool loadFromFile(const std::string& filename);
    void shuffle(std::default_random_engine& rng);
};

#endif // DECK_H
