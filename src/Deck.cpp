#include "Deck.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <random>
#include <chrono>

// We will use nlohmann/json library for parsing
#include "json.hpp" // The file is now in the same directory

using json = nlohmann::json;

bool Deck::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Could not open file: " << filename << std::endl;
        return false;
    }

    try {
        json data;
        file >> data;

        name = data["name"];
        for (const auto& item : data["cards"]) {
            Card card;
            card.id = item["id"];
            card.question = item["question"];
            card.answers = item["answers"].get<std::vector<std::string>>();
            card.correctAnswerIndex = item["correctAnswerIndex"];
            cards.push_back(card);
        }
    } catch (json::parse_error& e) {
        std::cerr << "JSON parse error: " << e.what() << std::endl;
        return false;
    }

    return true;
}

void Deck::shuffle(std::default_random_engine& rng) {
    std::shuffle(cards.begin(), cards.end(), rng);
}
