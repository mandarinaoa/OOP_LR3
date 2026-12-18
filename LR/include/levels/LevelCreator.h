#pragma once
#include "LevelData.h"
#include "Game.h"
#include "DifficultySettings.h"
#include <memory>

class LevelCreator{
public:
    std::unique_ptr<Game> createLevel(const LevelData& level, const DifficultySettings& settings = DifficultySettings()) const;
};