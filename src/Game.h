#ifndef GAME_H
#define GAME_H

#include <SDL.h>
#include <SDL_ttf.h>
#include "Deck.h"
#include <vector>
#include <string>
#include <random>

enum class GameState {
    ShowingQuestion,
    ShowingAnswer
};

class Game {
public:
    Game();
    ~Game();

    bool init();
    void run();

private:
    std::default_random_engine m_randomEngine;

    void loadCard();
    void cleanup();
    void processEvents();
    void render();
    void updateHintTexture();
    void handleJoystickButton(Uint8 button);
    void handleJoystickHat(Uint8 value);

    bool isRunning;
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;
    Deck currentDeck;
    SDL_Texture* questionTexture;
    SDL_Rect questionRect;
    SDL_Joystick* joystick;

    std::vector<SDL_Texture*> answerTextures;
    std::vector<SDL_Rect> answerRects;
    std::vector<SDL_Texture*> keyHintTextures;
    std::vector<SDL_Rect> keyHintRects;

    SDL_Texture* cardCounterTexture;
    SDL_Rect cardCounterRect;
    SDL_Texture* hintsTexture;
    SDL_Rect hintsRect;

    GameState gameState;
    int currentCardIndex;
    int selectedAnswerIndex;

    // Przechowuje potasowane odpowiedzi i nowy indeks poprawnej odpowiedzi dla bieżącej karty
    std::vector<std::string> currentShuffledAnswers;
    int currentCorrectShuffledIndex;

    // Oznaczenia przycisków na ramkach odpowiedzi
    std::vector<SDL_Texture*> answerKeyTextures;
    std::vector<SDL_Rect> answerKeyRects;

    std::vector<std::pair<std::string, int>> availableKeys;
};

#endif // GAME_H
