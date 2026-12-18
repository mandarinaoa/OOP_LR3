#include "EndlessMode.h"
#include <stdexcept>

LevelData EndlessMode::makeLevel(int levelNumber){
    if (!hasLevel(levelNumber)) {
        throw std::invalid_argument("Номер уровня должен быть положительным");
    }

    return generator.generate(levelNumber);
}

bool EndlessMode::hasLevel(int levelNumber) const{
    return levelNumber >= 1;
}

GameMode EndlessMode::getMode() const{
    return GameMode::endlessMode;
}