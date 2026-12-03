#include "Game.h"
#include "Renderer.h"
#include <algorithm>
#include <iostream>

Game::~Game() {
    if (sdlRenderer) SDL_DestroyRenderer(sdlRenderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}

bool Game::init() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << SDL_GetError() << '\n';
        return false;
    }
    if (!SDL_CreateWindowAndRenderer("WordSnake v0.4",Renderer::Width,Renderer::Height,
                                    0,&window,&sdlRenderer)) {
        std::cerr << SDL_GetError() << '\n';
        return false;
    }
    const char* base = SDL_GetBasePath();
    if (base) session.loadWords(std::string(base) + "assets/extra_words.txt");
    session.loadWords("assets/extra_words.txt");
    running=true;
    return true;
}

void Game::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type==SDL_EVENT_QUIT) { running=false; continue; }
        if (event.type!=SDL_EVENT_KEY_DOWN || event.key.repeat) continue;
        const auto key=event.key.key;
        if (key==SDLK_ESCAPE) {
            if (session.getState()==GameState::Menu) running=false;
            else session.toMenu();
            historyOffset=0;
            continue;
        }
        if (session.getState()==GameState::Menu) {
            if (key==SDLK_1) session.start(Difficulty::Easy);
            if (key==SDLK_2) session.start(Difficulty::Medium);
            if (key==SDLK_3) session.start(Difficulty::Hard);
            historyOffset=0;
            continue;
        }
        switch(key) {
            case SDLK_W: case SDLK_UP: session.steer(Direction::Up); break;
            case SDLK_S: case SDLK_DOWN: session.steer(Direction::Down); break;
            case SDLK_A: case SDLK_LEFT: session.steer(Direction::Left); break;
            case SDLK_D: case SDLK_RIGHT: session.steer(Direction::Right); break;
            case SDLK_P: session.togglePause(); break;
            case SDLK_PAGEUP:
                historyOffset=std::min(historyOffset+1,
                    std::max(0,static_cast<int>(session.getWordle().getHistory().size())-7));
                break;
            case SDLK_PAGEDOWN: historyOffset=std::max(0,historyOffset-1); break;
            default: break;
        }
    }
}

void Game::run() {
    Renderer view(sdlRenderer);
    Uint64 previous=SDL_GetTicksNS();
    double accumulator=0;
    while(running) {
        const Uint64 now=SDL_GetTicksNS();
        const double elapsed=std::min(0.25,static_cast<double>(now-previous)/1e9);
        previous=now;
        const auto before=session.getState();
        handleEvents();
        if (!running) break;
        if (session.getState()==GameState::Playing) {
            if (before!=GameState::Playing) accumulator=0;
            else accumulator+=elapsed;
            const double interval=1.0/session.getSnake().getSpeed();
            while(accumulator>=interval && session.getState()==GameState::Playing) {
                const auto guesses = session.getWordle().getHistory().size();
                session.tick();
                if (session.getWordle().getHistory().size() != guesses) historyOffset = 0;
                accumulator-=interval;
            }
        } else accumulator=0;
        view.draw(session,historyOffset);
        SDL_Delay(4);
    }
}
