#pragma once

#include "LevelData.h"
#include "GameMode.h"

class LevelStrategy {
public: 
    virtual LevelData makeLevel(int LevelNumber) = 0;
    virtual ~LevelStrategy() = default;
    virtual bool hasLevel(int levelNumber) const = 0;
    virtual GameMode getMode() const = 0;
};