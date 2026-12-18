#pragma once
#include "LevelStrategy.h"
#include "GeneratorRandomLevel.h"
#include <stdexcept>

template <int LevelCount>
class RandomLevels final : public LevelStrategy{
    static_assert(LevelCount > 0, "Количество уровней должно быть положительным");
    GeneratorRandomLevel generator;
public:
    LevelData makeLevel(int levelNumber) override{
        if (!hasLevel(levelNumber)){
            throw std::invalid_argument("Такого уровня не существует");
        }
        return generator.generate(levelNumber);
    }
    bool hasLevel(int levelNumber) const override {
        return levelNumber >= 1 &&  levelNumber <= LevelCount;
    }
    GameMode getMode() const override{
        return GameMode::randomLevels;
    }
};
