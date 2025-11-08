#include "Game.h"
#include <iostream>
#include <string>
#include <algorithm>
#include <random>
#include <chrono>

Game::Game() :
    isRunning(false),
    window(nullptr),
    renderer(nullptr),
    font(nullptr),
    questionTexture(nullptr),
    cardCounterTexture(nullptr),
    hintsTexture(nullptr),
    joystick(nullptr),
    currentCardIndex(0),
    gameState(GameState::ShowingQuestion),
    selectedAnswerIndex(0),
    currentCorrectShuffledIndex(-1)
{
    // Inicjalizacja generatora losowości za pomocą std::random_device dla lepszej jakości losowości
    std::random_device rd;
    m_randomEngine.seed(rd());
}

Game::~Game() {
    cleanup();
}

bool Game::init() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_JOYSTICK) < 0) {
        std::cerr << "Could not initialize SDL: " << SDL_GetError() << std::endl;
        return false;
    }

    if (TTF_Init() == -1) {
        std::cerr << "Could not initialize TTF: " << TTF_GetError() << std::endl;
        return false;
    }

    // Otwórz pierwszy dostępny joystick
    if (SDL_NumJoysticks() > 0) {
        joystick = SDL_JoystickOpen(0);
        if (!joystick) {
             std::cerr << "Could not open joystick 0: " << SDL_GetError() << std::endl;
        }
    }


    window = SDL_CreateWindow("10xcards", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 640, 480, SDL_WINDOW_SHOWN);
    if (!window) {
        std::cerr << "Could not create window: " << SDL_GetError() << std::endl;
        return false;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cerr << "Could not create renderer: " << SDL_GetError() << std::endl;
        return false;
    }

    availableKeys = {
        {"góra", 0x1}, {"góra/prawo", 0x9}, {"prawo", 0x8},
        {"prawo/dół", 0xa}, {"dół", 0x2}, {"dół/lewo", 0x6},
        {"lewo", 0x4}, {"lewo/góra", 0x5}, {"menu", 0x10000},
        {"x", 0x80}, {"y", 0x40}, {"a", 0x10},
        {"b", 0x20}, {"L1", 0x400}, {"L2", 0x1000},
        {"R1", 0x800}, {"R2", 0x2000}
    };

    char* basePath_c = SDL_GetBasePath();
    if (!basePath_c) {
        std::cerr << "Could not get base path: " << SDL_GetError() << std::endl;
        SDL_free(basePath_c);
        return false;
    }
    std::string basePath(basePath_c);
    SDL_free(basePath_c);

    std::string fontPath = basePath + "data/Roboto-Regular.ttf";
    font = TTF_OpenFont(fontPath.c_str(), 24);
    if (!font) {
        std::cerr << "Could not load font: " << TTF_GetError() << " at path: " << fontPath << std::endl;
        return false;
    }

    std::string deckPath = basePath + "data/slowniczek.json";
    if (!currentDeck.loadFromFile(deckPath)) {
        std::cerr << "Could not load deck from path: " << deckPath << std::endl;
        return false;
    }
    
    loadCard();
    updateHintTexture();

    isRunning = true;
    return true;
}

void Game::run() {
    const int FPS = 60;
    const int frameDelay = 1000 / FPS;
    Uint32 frameStart;
    int frameTime;
    while (isRunning) {
        frameStart = SDL_GetTicks();
        processEvents();
        render();
        frameTime = SDL_GetTicks() - frameStart;
        if (frameDelay > frameTime) {
            SDL_Delay(frameDelay - frameTime);
        }
    }
}

void Game::processEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            isRunning = false;
        }

        // Obsługa przycisków Joysticka
        if (event.type == SDL_JOYBUTTONDOWN) {
            handleJoystickButton(event.jbutton.button);
        }

        // Obsługa D-Pada (Hat)
        if (event.type == SDL_JOYHATMOTION) {
            handleJoystickHat(event.jhat.value);
        }

        // Awaryjna obsługa klawiatury do testów
        if (event.type == SDL_KEYDOWN) {
            switch (event.key.keysym.sym) {
                case SDLK_ESCAPE:
                    isRunning = false;
                    break;
            }
        }
    }
}

void Game::handleJoystickButton(Uint8 button) {
    if (gameState == GameState::ShowingQuestion) {
        int chosenAnswerIndex = -1;
        switch (button) {
            // Mapowanie przycisków Y, X, B, A na odpowiedzi 0, 1, 2, 3
            case 2: chosenAnswerIndex = 0; break; // Y -> Odpowiedź lewa-górna
            case 3: chosenAnswerIndex = 1; break; // X -> Odpowiedź prawa-górna
            case 1: chosenAnswerIndex = 2; break; // B -> Odpowiedź lewa-dolna
            case 0: chosenAnswerIndex = 3; break; // A -> Odpowiedź prawa-dolna

            case 7: // Przycisk START: Tasuj
                currentDeck.shuffle(m_randomEngine);
                currentCardIndex = 0;
                loadCard();
                break;
            case 13: // Przycisk MENU: Wyjdź
                isRunning = false;
                break;
        }

        if (chosenAnswerIndex != -1) {
            selectedAnswerIndex = chosenAnswerIndex; // Zapisz, którą odpowiedź wybrał gracz
            gameState = GameState::ShowingAnswer;
            updateHintTexture();
        }
    } else { // GameState::ShowingAnswer
        switch (button) {
            case 0: // A, B, X, Y lub jakikolwiek inny, aby przejść dalej
            case 1:
            case 2:
            case 3:
                currentCardIndex = (currentCardIndex + 1) % currentDeck.cards.size();
                loadCard();
                break;
            case 13: // Przycisk MENU: Wyjdź
                isRunning = false;
                break;
        }
    }
}

void Game::handleJoystickHat(Uint8 value) {
    // D-Pad jest teraz nieaktywny w nawigacji po odpowiedziach
}

void Game::render() {
    SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
    SDL_RenderClear(renderer);

    if (questionTexture) {
        SDL_RenderCopy(renderer, questionTexture, NULL, &questionRect);
    }

    for (size_t i = 0; i < answerTextures.size(); ++i) {
        int col = i % 2;
        int row = i / 2;
        SDL_Rect frameRect = { 20 + (col * 300), 180 + (row * 110), 280, 100 };

        // Logika kolorów ramek
        if (gameState == GameState::ShowingQuestion) {
            SDL_SetRenderDrawColor(renderer, 150, 150, 150, 255); // Zawsze szara ramka
        } else { // ShowingAnswer
            int correctAnswerIndex = currentCorrectShuffledIndex;
            if (i == correctAnswerIndex) {
                SDL_SetRenderDrawColor(renderer, 100, 255, 100, 255); // Poprawna -> Zielona
            } else if (i == selectedAnswerIndex) {
                SDL_SetRenderDrawColor(renderer, 255, 100, 100, 255); // Wybrana, niepoprawna -> Czerwona
            } else {
                SDL_SetRenderDrawColor(renderer, 150, 150, 150, 255); // Pozostałe -> Szare
            }
        }

        // Rysowanie grubszej ramki (3px)
        SDL_RenderDrawRect(renderer, &frameRect);
        frameRect.x++; frameRect.y++; frameRect.w -= 2; frameRect.h -= 2;
        SDL_RenderDrawRect(renderer, &frameRect);
        frameRect.x++; frameRect.y++; frameRect.w -= 2; frameRect.h -= 2;
        SDL_RenderDrawRect(renderer, &frameRect);


        // Pozycja i renderowanie tekstu odpowiedzi
        SDL_Rect answerRenderRect = answerRects[i];
        answerRenderRect.x = frameRect.x + 15;
        answerRenderRect.y = frameRect.y + (frameRect.h / 2) - (answerRenderRect.h / 2);
        SDL_RenderCopy(renderer, answerTextures[i], NULL, &answerRenderRect);

        // Renderowanie oznaczenia przycisku (Y, X, B, A)
        if (i < answerKeyTextures.size()) {
            SDL_Rect keyRenderRect = answerKeyRects[i];
            keyRenderRect.x = frameRect.x + frameRect.w - keyRenderRect.w - 15;
            keyRenderRect.y = frameRect.y + (frameRect.h / 2) - (keyRenderRect.h / 2);
            SDL_RenderCopy(renderer, answerKeyTextures[i], NULL, &keyRenderRect);
        }
    }

    if (cardCounterTexture) SDL_RenderCopy(renderer, cardCounterTexture, NULL, &cardCounterRect);
    if (hintsTexture) {
        SDL_RenderCopy(renderer, hintsTexture, NULL, &hintsRect);
    }

    SDL_RenderPresent(renderer);
}

void Game::cleanup() {
    if (questionTexture) SDL_DestroyTexture(questionTexture);
    if (cardCounterTexture) SDL_DestroyTexture(cardCounterTexture);
    if (hintsTexture) SDL_DestroyTexture(hintsTexture);

    for (auto texture : answerTextures) {
        if (texture) SDL_DestroyTexture(texture);
    }
    answerTextures.clear();

    for (auto texture : keyHintTextures) {
        if (texture) SDL_DestroyTexture(texture);
    }
    keyHintTextures.clear();

    for (auto texture : answerKeyTextures) {
        if (texture) SDL_DestroyTexture(texture);
    }
    answerKeyTextures.clear();

    if (joystick) {
        SDL_JoystickClose(joystick);
    }
    if (font) TTF_CloseFont(font);
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
}

void Game::updateHintTexture() {
    SDL_Color textColor = {255, 255, 255, 255};
    std::string hintText;
    if (gameState == GameState::ShowingQuestion) {
        hintText = "(Y,X,B,A): Wybierz | START: Tasuj | MENU: Wyjdz";
    } else {
        hintText = "Dowolny przycisk: Nastepna karta | MENU: Wyjdz";
    }

    if (hintsTexture) {
        SDL_DestroyTexture(hintsTexture);
        hintsTexture = nullptr;
    }

    SDL_Surface* textSurface = TTF_RenderUTF8_Blended(font, hintText.c_str(), textColor);
    if (textSurface) {
        hintsTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
        hintsRect = { (640 - textSurface->w) / 2, 480 - 5 - textSurface->h, textSurface->w, textSurface->h };
        SDL_FreeSurface(textSurface);
    }
}

void Game::loadCard() {
    if (currentCardIndex < 0 || currentCardIndex >= currentDeck.cards.size()) {
        return;
    }
    gameState = GameState::ShowingQuestion;
    selectedAnswerIndex = 0;

    // Pobierz bieżącą kartę
    const auto& card = currentDeck.cards[currentCardIndex];

    // Zapamiętaj tekst poprawnej odpowiedzi
    std::string correctAnswerText = card.answers[card.correctAnswerIndex];

    // Skopiuj i potasuj odpowiedzi
    currentShuffledAnswers = card.answers;
    std::shuffle(currentShuffledAnswers.begin(), currentShuffledAnswers.end(), m_randomEngine);

    // Znajdź nowy indeks poprawnej odpowiedzi
    auto it = std::find(currentShuffledAnswers.begin(), currentShuffledAnswers.end(), correctAnswerText);
    if (it != currentShuffledAnswers.end()) {
        currentCorrectShuffledIndex = std::distance(currentShuffledAnswers.begin(), it);
    } else {
        currentCorrectShuffledIndex = -1; // Błąd, nie powinno się zdarzyć
    }


    // Czyszczenie starych tekstur
    for (auto texture : answerTextures) SDL_DestroyTexture(texture);
    answerTextures.clear();
    answerRects.clear();
    for (auto texture : answerKeyTextures) SDL_DestroyTexture(texture);
    answerKeyTextures.clear();
    answerKeyRects.clear();

    SDL_Color textColor = { 255, 255, 255 };
    SDL_Color keyColor = { 180, 180, 200 };

    // Update card counter position
    std::string counterText = "Card " + std::to_string(currentCardIndex + 1) + "/" + std::to_string(currentDeck.cards.size());
    SDL_Surface* counterSurface = TTF_RenderUTF8_Blended(font, counterText.c_str(), textColor);
    if (counterSurface) {
        if (cardCounterTexture) SDL_DestroyTexture(cardCounterTexture);
        cardCounterTexture = SDL_CreateTextureFromSurface(renderer, counterSurface);
        cardCounterRect = { 20, 480 - 20 - counterSurface->h, counterSurface->w, counterSurface->h }; // Bottom-left
        SDL_FreeSurface(counterSurface);
    }

    // Move question up
    std::string questionText = currentDeck.cards[currentCardIndex].question;
    SDL_Surface* questionSurface = TTF_RenderUTF8_Blended_Wrapped(font, questionText.c_str(), textColor, 600);
    if (questionSurface) {
        if (questionTexture) SDL_DestroyTexture(questionTexture);
        questionTexture = SDL_CreateTextureFromSurface(renderer, questionSurface);
        questionRect = { (640 - questionSurface->w) / 2, 10, questionSurface->w, questionSurface->h };
        SDL_FreeSurface(questionSurface);
    }

    // Load answers
    const std::vector<std::string> keyLabels = {"Y", "X", "B", "A"};

    for (size_t i = 0; i < currentShuffledAnswers.size(); ++i) {
        // Answer texture
        SDL_Surface* answerSurface = TTF_RenderUTF8_Blended_Wrapped(font, currentShuffledAnswers[i].c_str(), textColor, 220); // Zmniejszono szerokość dla tekstu
        if (answerSurface) {
            answerTextures.push_back(SDL_CreateTextureFromSurface(renderer, answerSurface));
            answerRects.push_back({0, 0, answerSurface->w, answerSurface->h});
            SDL_FreeSurface(answerSurface);
        }

        // Key label texture
        if (i < keyLabels.size()) {
            SDL_Surface* keySurface = TTF_RenderUTF8_Blended(font, keyLabels[i].c_str(), {255, 255, 0, 255}); // Żółty
            if (keySurface) {
                answerKeyTextures.push_back(SDL_CreateTextureFromSurface(renderer, keySurface));
                answerKeyRects.push_back({0, 0, keySurface->w, keySurface->h});
                SDL_FreeSurface(keySurface);
            }
        }
    }

    updateHintTexture();
}
