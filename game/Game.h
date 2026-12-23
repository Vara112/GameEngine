#pragma once

#include <SDL3/SDL_stdinc.h>

struct GameState {
    Uint64 elapsedTime = 0;   //TODO: Convert to Class
    int toggle = 0;

};

void GameUpdate(GameState &game, Uint64 deltaTime);

void GameRender(const GameState &game);

bool GameInit(GameState &game);