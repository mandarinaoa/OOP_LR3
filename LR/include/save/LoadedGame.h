#pragma once
#include "Game.h"
#include "GameMode.h"
#include <memory>


struct LoadedGame{
    GameMode mode;
    int levelNumber;
    std::unique_ptr<Game> game;
};