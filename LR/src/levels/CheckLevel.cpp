#include "CheckLevel.h"
#include "FixLevels.h"
#include "RandomLevels.h"
#include "EndlessMode.h"

bool CheckLevel::hasLevel(GameMode mode, int levelNumber) const{
    switch (mode) {
        case GameMode::fixLevels:{
            FixLevels strategy;
            return strategy.hasLevel(levelNumber);
        }
        case GameMode::randomLevels:{
            RandomLevels<RANDOM_LEVELS_CNT> strategy;
            return strategy.hasLevel(levelNumber);
        }
        case GameMode::endlessMode:{
            EndlessMode strategy;
            return strategy.hasLevel(levelNumber);
        }
    }
    return false;
}