#include "Game.h"
#include <SDL3/SDL_main.h>

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    Game game;
    if (!game.init()) return 1;
    game.run();
    return 0;
}
