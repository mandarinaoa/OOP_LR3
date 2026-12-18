#pragma once
#include "GameMode.h"

class CheckLevel{
public:
    static constexpr int RANDOM_LEVELS_CNT = 3;
    bool hasLevel(GameMode mode, int levelNumber) const;
};