#pragma once
#include <SDL3/SDL.h>
#include "GameSession.h"

class Game {
    SDL_Window* window = nullptr;
    SDL_Renderer* sdlRenderer = nullptr;
    GameSession session;
    bool running = false;
    int historyOffset = 0;
    void handleEvents();
public:
    ~Game();
    bool init();
    void run();
};
