#pragma once
#include "Randomizer.h"
#include "Difficulty.h"
#include "Modifier.h"
#include <vector>


class DifficultySettings{
    Difficulty difficulty = Difficulty::easy;
    std::vector<Modifier> modifiers;
public:
    DifficultySettings() = default;
    DifficultySettings(Difficulty difficulty, Randomizer& randomizer);
    DifficultySettings(Difficulty difficulty, const std::vector<Modifier>& modifiers);
    Difficulty getDifficulty() const;
    const std::vector<Modifier>& getModifiers() const;
    bool hasModifier(Modifier modifier) const;
    int enemyRankBonus() const;
};
