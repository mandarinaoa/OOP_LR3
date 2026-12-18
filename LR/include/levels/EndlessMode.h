#pragma once
#include "LevelStrategy.h"
#include "GeneratorRandomLevel.h"

class EndlessMode final : public LevelStrategy{
    GeneratorRandomLevel generator;
public:
    LevelData makeLevel(int levelNumber) override;
    bool hasLevel(int levelNumber) const override;
    GameMode getMode() const override;
};
