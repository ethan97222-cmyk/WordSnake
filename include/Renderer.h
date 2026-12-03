#pragma once
#include <SDL3/SDL.h>
#include "GameSession.h"

class Renderer {
    SDL_Renderer* renderer;
    void rect(float x, float y, float w, float h, SDL_Color color);
    void text(float x, float y, const std::string& s, SDL_Color c, float scale = 1);
    void panel(const GameSession& session, int offset);
public:
    explicit Renderer(SDL_Renderer* r) : renderer(r) {}
    static constexpr int Width = 1000;
    static constexpr int Height = 680;
    void draw(const GameSession& session, int historyOffset);
};
